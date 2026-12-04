#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "drv_SerialToSpi.h"
#include "../glob_def.h"


enum {
    FT_OPEN_BY_LOCATION = 4,
    SPI_CLOCK_AND_MOSI_OUTPUTS = 0x03, /* D0 and D1. D2 is MISO. */
    SPI_FIRST_CS_BIT = 3,
    SPI_CS_COUNT = 5,
    SPI_CS_IDLE = 0xF8, /* D3..D7 are reserved for active-low CS. */
    SPI_OUTPUT_MASK = SPI_CLOCK_AND_MOSI_OUTPUTS | SPI_CS_IDLE,
    SPI_MAX_TRANSFER = 64
};

enum {
    IODIR = 0x00,
    IOCON = 0x0A,
    GPIO  = 0x12,
    OLAT  = 0x14,
    HAEN  = 0x08
};

static HMODULE driver;
static HANDLE device;
static unsigned int initialized_selects;
static unsigned int verified_addresses[SPI_CS_COUNT];

static struct {
    ULONG (WINAPI *OpenEx)(void *, DWORD, HANDLE *);
    ULONG (WINAPI *SetTimeouts)(HANDLE, DWORD, DWORD);
    ULONG (WINAPI *SetLatencyTimer)(HANDLE, UCHAR);
    ULONG (WINAPI *SetUSBParameters)(HANDLE, DWORD, DWORD);
    ULONG (WINAPI *GetQueueStatus)(HANDLE, DWORD *);
    ULONG (WINAPI *SetBitMode)(HANDLE, UCHAR, UCHAR);
    ULONG (WINAPI *Purge)(HANDLE, ULONG);
    ULONG (WINAPI *Write)(HANDLE, void *, DWORD, DWORD *);
    ULONG (WINAPI *Read)(HANDLE, void *, DWORD, DWORD *);
    ULONG (WINAPI *Close)(HANDLE);
} ft;

static int ft_ok(const char *operation, ULONG status)
{
    char message[160];

    if (status == 0)
        return 1;

    snprintf(message, sizeof message, "SERIAL_TO_SPI: %s failed (D2XX status %lu)",
             operation, (unsigned long)status);
    LogWrite(LOG_EVENT,message);
    return 0;
}

void SerialToSpi_Close(void)
{
    initialized_selects = 0;
    memset(verified_addresses, 0, sizeof verified_addresses);

    if (device) {
        ft_ok("FT_SetBitMode(reset on close)", ft.SetBitMode(device, 0, 0));
        ft_ok("FT_Close", ft.Close(device));
        device = NULL;
    }

    if (driver) {
        FreeLibrary(driver);
        driver = NULL;
        memset(&ft, 0, sizeof ft);
    }
}

static int load_driver(void)
{
    driver = LoadLibraryExA("ftd2xx.dll", NULL,
                            0x00000800UL /* LOAD_LIBRARY_SEARCH_SYSTEM32 */);
    if (!driver) {
        DWORD error = GetLastError();
        char message[160];

        snprintf(message, sizeof message,
                 "SERIAL_TO_SPI: cannot load ftd2xx.dll (Win32 error %lu)",
                 (unsigned long)error);
        LogWrite(LOG_EVENT,message);
        return 0;
    }

#define LOAD_FT(name) do {                                           \
    FARPROC entry = GetProcAddress(driver, "FT_" #name);              \
    if (!entry) {                                                    \
        LogWrite(LOG_EVENT,"SERIAL_TO_SPI: missing D2XX export FT_" #name);      \
        return 0;                                                    \
    }                                                                \
    memcpy(&ft.name, &entry, sizeof ft.name);                         \
} while (0)

    LOAD_FT(OpenEx);
    LOAD_FT(SetTimeouts);
    LOAD_FT(SetLatencyTimer);
    LOAD_FT(SetUSBParameters);
    LOAD_FT(GetQueueStatus);
    LOAD_FT(SetBitMode);
    LOAD_FT(Purge);
    LOAD_FT(Write);
    LOAD_FT(Read);
    LOAD_FT(Close);

#undef LOAD_FT

    return 1;
}

static int write_bytes(UCHAR *bytes, DWORD size)
{
    DWORD written = 0;

    return ft_ok("FT_Write", ft.Write(device, bytes, size, &written)) &&
           written == size;
}

static int sync_mpsse(UCHAR opcode)
{
    UCHAR request[] = { opcode, 0x87 };
    UCHAR reply[64];
    DWORD queued, received, total = 0, i;
    int attempt;

    if (!write_bytes(request, sizeof request))
        return 0;

    for (attempt = 0; attempt < 100; ++attempt) {
        if (!ft_ok("FT_GetQueueStatus", ft.GetQueueStatus(device, &queued)) ||
            queued > sizeof reply - total)
            return 0;

        if (queued != 0) {
            received = 0;
            if (!ft_ok("FT_Read(sync)",
                       ft.Read(device, reply + total, queued, &received)) ||
                received > queued)
                return 0;

            total += received;
            for (i = 1; i < total; ++i) {
                if (reply[i - 1] == 0xFA && reply[i] == opcode)
                    return 1;
            }
        }
        Sleep(10);
    }

    return 0;
}

static int open_mpsse(DWORD location)
{
    /* SPI mode 0, MSB first, 100 kHz. Start with all selects high. */
    UCHAR setup[] = {
        0x8A, 0x97, 0x8D, 0x86, 0x2B, 0x01,
        0x80, SPI_CS_IDLE, SPI_OUTPUT_MASK, 0x85
    };
    HANDLE opened = NULL;

    if (!ft_ok("FT_OpenEx",
               ft.OpenEx((void *)(ULONG_PTR)location, FT_OPEN_BY_LOCATION,
                         &opened)) || !opened)
        return 0;

    device = opened;
    if (!ft_ok("FT_SetTimeouts", ft.SetTimeouts(device, 2000, 2000)) ||
        !ft_ok("FT_SetLatencyTimer", ft.SetLatencyTimer(device, 2)) ||
        !ft_ok("FT_SetUSBParameters",
               ft.SetUSBParameters(device, 65536, 65536)) ||
        !ft_ok("FT_SetBitMode(reset)", ft.SetBitMode(device, 0, 0)))
        return 0;

    Sleep(50);
    if (!ft_ok("FT_Purge(before MPSSE)", ft.Purge(device, 3)) ||
        !ft_ok("FT_SetBitMode(MPSSE)", ft.SetBitMode(device, 0, 2)))
        return 0;

    Sleep(100);
    if (!ft_ok("FT_Purge(after MPSSE)", ft.Purge(device, 3)))
        return 0;

    if (!sync_mpsse(0xAA) && !sync_mpsse(0xAB)) {
        LogWrite(LOG_EVENT,"SERIAL_TO_SPI: MPSSE synchronization failed");
        return 0;
    }

    return write_bytes(setup, sizeof setup);
}

static int spi_transfer(UCHAR chip_select, const UCHAR *tx,
                        UCHAR *rx, DWORD size)
{
    UCHAR frame[6 + SPI_MAX_TRANSFER + 4];
    DWORD end, received = 0;

    if (!device || !tx || !rx || size == 0 || size > SPI_MAX_TRANSFER ||
        chip_select == 0 || (chip_select & (chip_select - 1)) != 0 ||
        (chip_select & SPI_CS_IDLE) != chip_select) {
        LogWrite(LOG_EVENT,"SERIAL_TO_SPI: invalid SPI transfer");
        return 0;
    }

    /* Assert the target's active-low CS and keep every other CS high. */
    frame[0] = 0x80;
    frame[1] = (UCHAR)(SPI_CS_IDLE & ~chip_select);
    frame[2] = SPI_OUTPUT_MASK;

    /* SPI mode 0, MSB first. MPSSE encodes the byte count as size - 1. */
    frame[3] = 0x31;
    frame[4] = (UCHAR)(size - 1);
    frame[5] = 0;
    memcpy(frame + 6, tx, size);

    /* Deassert all selects before flushing the receive data. */
    end = 6 + size;
    frame[end]     = 0x80;
    frame[end + 1] = SPI_CS_IDLE;
    frame[end + 2] = SPI_OUTPUT_MASK;
    frame[end + 3] = 0x87;

    return write_bytes(frame, end + 4) &&
           ft_ok("FT_Read(SPI)", ft.Read(device, rx, size, &received)) &&
           received == size;
}

static int reg_io(UCHAR chip_select, int address, UCHAR reg, UCHAR *value, int read)
{
    UCHAR tx[] = {
        (UCHAR)(0x40 | (address << 1) | read),
        reg,
        read ? 0 : *value
    };
    UCHAR rx[sizeof tx];

    if (!spi_transfer(chip_select, tx, rx, sizeof tx))
        return 0;

    if (read)
        *value = rx[2];

    return 1;
}

/* Verify a responding MCP23S17 in BANK=0. */
static int probe_chip(UCHAR chip_select, int address)
{
    UCHAR config = 0, mirror = 0, challenge, echo = 0;
    int read_ok, restored;

    if (!reg_io(chip_select, address, IOCON, &config, 1) ||
        (config & (0x81 | HAEN)) != HAEN)
        return 0;

    /* Change and restore one IOCON bit to confirm a live SPI response. */
    challenge = config ^ 0x20;
    if (!reg_io(chip_select, address, IOCON, &challenge, 0))
        return 0;

    read_ok = reg_io(chip_select, address, IOCON + 1, &echo, 1);
    restored = reg_io(chip_select, address, IOCON, &config, 0);
    return read_ok && restored && echo == challenge &&
           reg_io(chip_select, address, IOCON, &mirror, 1) && mirror == config;
}

static int change_bit(UCHAR chip_select, int address, UCHAR reg, UCHAR mask, int set)
{
    UCHAR before = 0, wanted, actual = 0;

    if (!reg_io(chip_select, address, reg, &before, 1))
        return 0;

    wanted = set ? (UCHAR)(before | mask) : (UCHAR)(before & ~mask);
    if (wanted != before && !reg_io(chip_select, address, reg, &wanted, 0))
        return 0;

    return reg_io(chip_select, address, reg, &actual, 1) && actual == wanted;
}

static int connect_bus(const char *cfg)
{
    char path[MAX_PATH], message[160], text[32], *end;
    DWORD length = GetFullPathNameA(cfg, sizeof path, path, NULL);
    unsigned long location;

    if (!length || length >= sizeof path) {
        LogWrite(LOG_EVENT,"SERIAL_TO_SPI: invalid configuration path");
        return 0;
    }

    length = GetPrivateProfileStringA("SERIAL_TO_SPI", "LocationId", "",
                                      text, sizeof text, path);
    if (!length || length == sizeof text - 1 || text[0] < '0' || text[0] > '9') {
        LogWrite(LOG_EVENT,"SERIAL_TO_SPI: invalid or missing LocationId");
        return 0;
    }

    errno = 0;
    location = strtoul(text, &end, 0);
    if (*end != '\0' || errno == ERANGE || location == 0 || location > 0xffffffffUL) {
        LogWrite(LOG_EVENT,"SERIAL_TO_SPI: invalid LocationId");
        return 0;
    }

    if (!load_driver()) {
        SerialToSpi_Close();
        return 0;
    }

    if (!open_mpsse((DWORD)location)) {
        snprintf(message, sizeof message,
                 "SERIAL_TO_SPI: FTDI setup failed at location 0x%lX", location);
        LogWrite(LOG_EVENT,message);
        SerialToSpi_Close();
        return 0;
    }

    return 1;
}

int SerialToSpi_SetGpio(const char *cfg, const char *pin, const char *level)
{
    char message[160];
    UCHAR port, mask, chip_select, config = HAEN, actual = 0;
    int high, observed, address, cs;

    if (!cfg || !pin || !level ||
        strlen(pin) != 13 || strncmp(pin, "ADD", 3) != 0 ||
        pin[3] < '0' || pin[3] > '7' || strncmp(pin + 4, "CS", 2) != 0 ||
        pin[6] < '0' || pin[6] >= '0' + SPI_CS_COUNT ||
        strncmp(pin + 7, "GPIO", 4) != 0 ||
        (pin[11] != 'A' && pin[11] != 'B') || pin[12] < '0' || pin[12] > '7' ||
        (strcmp(level, "0") != 0 && strcmp(level, "1") != 0)) {
        LogWrite(LOG_EVENT,"SERIAL_TO_SPI: expected ADD0CS0GPIOA0 (ADD0..7, CS0..4), with Data 0 or 1");
        return 0;
    }

    if (!device && !connect_bus(cfg))
        return 0;

    address = pin[3] - '0';
    cs = pin[6] - '0';
    chip_select = (UCHAR)(1u << (SPI_FIRST_CS_BIT + cs));

    if ((initialized_selects & (1u << cs)) == 0) {
        /* Set HAEN before reading shared MISO. The second write covers
           Rev. A chips with A2 high. */
        if (!reg_io(chip_select, 0, IOCON, &config, 0) ||
            !reg_io(chip_select, 4, IOCON, &config, 0)) {
            snprintf(message, sizeof message,
                     "SERIAL_TO_SPI: hardware address setup failed on CS%d", cs);
            LogWrite(LOG_EVENT,message);
            SerialToSpi_Close();
            return 0;
        }
        initialized_selects |= 1u << cs;
    }

    if ((verified_addresses[cs] & (1u << address)) == 0) {
        if (!probe_chip(chip_select, address)) {
            snprintf(message, sizeof message,
                     "SERIAL_TO_SPI: MCP23S17 probe failed at address %d on CS%d",
                     address, cs);
            LogWrite(LOG_EVENT,message);
            SerialToSpi_Close();
            return 0;
        }
        verified_addresses[cs] |= 1u << address;
    }

    port = (UCHAR)(pin[11] - 'A');
    mask = (UCHAR)(1u << (pin[12] - '0'));
    high = level[0] == '1';

    /* Set the latch before enabling the output and preserve adjacent pins. */
    if (!change_bit(chip_select, address, OLAT + port, mask, high) ||
        !change_bit(chip_select, address, IODIR + port, mask, 0) ||
        !reg_io(chip_select, address, GPIO + port, &actual, 1)) {
        snprintf(message, sizeof message,
                 "SERIAL_TO_SPI: %s write or register verification failed", pin);
        LogWrite(LOG_EVENT,message);
        SerialToSpi_Close();
        return 0;
    }

    observed = (actual & mask) != 0;
    if (observed != high) {
        snprintf(message, sizeof message,
                 "SERIAL_TO_SPI: %s readback mismatch (expected %d, read %d)",
                 pin, high, observed);
        LogWrite(LOG_EVENT,message);
        SerialToSpi_Close();
        return 0;
    }

    return 1;
}