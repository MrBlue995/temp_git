# NIU SPI Monitor

The monitor acquires raw SPI replies from the NIU over FTDI D2XX/MPSSE and displays the named firmware signals from verified PrivateNIU frames.

## Install and launch

1. Use Windows with CPython 3.10 or later. Include **Tcl/Tk and IDLE** in the Python installation. The app uses Tkinter and the standard library, so there are no packages to install with pip.
2. Install the FTDI D2XX driver for your adapter. The reader loads the system `ftd2xx.dll`. Python and the loaded DLL must have matching architectures.
3. Extract the entire folder, then open CMD in the folder containing `niu_spi_gui.py`. Use the adapter location and chip select from your bench setup.

```cmd
py -m tkinter
py niu_spi_gui.py --location 0x131 --cs 0
```

The first command opens Python's Tk test window. Close it before launching the monitor. Use **Start** to begin communication and **Stop** before changing the capture settings. The FTDI must be the sole SPI master on the bench. As with the original reader, the outgoing SPI bytes are zero, which the NIU sees as an invalid control frame. Closing the monitor waits for the current D2XX call to finish and releases the adapter.

## Monitor

- **Raw SPI Console** shows the local receipt timestamp with milliseconds, byte count and literal hex bytes for each displayed transfer. Pause freezes the console alone. Resume starts showing new transfers and Clear removes the visible history and pending console entries.
- **Decoded sensor data** updates from the latest accepted packet. The Analog Inputs tab includes nested vibration sensors and velocimeter fields. Separate tabs cover Discrete Inputs, Built-In Test and Peripheral Faults. Values reflect the last accepted frame, identified by sequence and time. **Byte / bit** refers to the offset within the SPI payload and the bit index within its C storage word.
- **Received** counts full transfers returned by D2XX, **Invalid** counts frames rejected by the decoder, and **Recovered** separately counts frames accepted with a partial CRC after a one-bit correction. **SPI Hz** measures completed transfers per second. **Signal refresh Hz** measures how often the GUI displays a newly decoded signal set. Both are measured over the most recent display interval of about one second.
- **SCLK (kHz)** controls the FTDI bit clock and defaults to 100. Stop acquisition before entering a new value. The monitor shows the clock produced by the divisor, rounded down to the nearest supported frequency. For example, 500 and 1000 kHz are exact, while a request for 8000 kHz produces 7500 kHz. The transfer gap is independent of SCLK. The original CLI also accepts `--clock-khz 500`.
- The raw display retains 500 lines. An acquisition queue holds up to 128 pending console frames. **Console drops** counts frames overwritten in that queue. Pausing discards console entries without affecting acquisition, validation or the signal table.

## Frame profiles and the bench capture

**100 words · PrivateNIU** clocks 216 bytes and enables the source-verified field mapping. The default allows only a matching full 16-bit CRC. When a frame starts with `2D 2D` or `AD 2D`, the decoder inspects the header after discarding the extra leading sample. **Allow 1-bit recovery** permits accepting that shifted frame only when all header fields match the chosen profile and the 15 captured CRC bits match. The final CRC bit was outside the capture. The raw console always displays the original bytes.

The supplied bench sample starts with `2D 2D 00 00 80 00 80 00 80 3B 80`. Reversing the candidate shift yields the expected magic, protocol version, message type and direction, followed by `00 77`, or 119 payload words. The 216-byte reader did not clock the full 254 bytes that this header indicates. **119 words · Framing only** is a diagnostic option for a bench image that uses this longer envelope. It clocks 254 bytes and checks the v1 envelope and CRC. Named values stay blank because the deployed image's field layout has not been established. If the bench is meant to run the checked-in 216-byte firmware, confirm the flashed build before selecting the longer profile.

## Verified mapping

Source snapshot `MrBlue995/PrivateNIU@3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758`.

The scheduler calls the Sense data manager with `&gInputSensor`. The transmit path copies the first 200 bytes of its `uint16_t rawData[119]` overlay directly into a 16-bit MibSPI2 transmit frame. The 119-word array capacity and the 100-word configured wire payload are distinct. The header occupies 14 bytes and includes two sequence words, high word first. The CRC covers the header and payload in wire order, high byte first per word, with seed `0xFFFF` and reflected polynomial `0xA001`.

| Payload bytes | C member | Representation |
| --- | --- | --- |
| 0–55 | `inputAnalog` scalar fields | 28 signed 16-bit values |
| 56–67 | `inputAnalog.Trbn_Vibr_Sensor` | 6 signed 16-bit values |
| 68–79 | `inputAnalog.Compressor_Vibr_Sensor` | 6 signed 16-bit values |
| 80–91 | `inputAnalog.GB_Vibr_Sensor` | 6 signed 16-bit values |
| 92–95 | `inputAnalog.Velocimeter` | 2 signed 16-bit values |
| 96–99 | `inputDiscrete` | One 32-bit bitfield storage word, declaration order from bit 31 |
| 100–107 | `inputBit` | Two 32-bit words. The firmware writes flags with `31 - (position % 32)` |
| 108–109 | `inputPeripheralFault.faultWord` | One 16-bit word. Implemented bits 1–10 |
| 110–111 | Structure tail padding | Uninterpreted |
| 112–199 | Remaining transmitted raw overlay | Uninterpreted |

The schema reads scalars in big-endian byte order. The offsets and representative bitfield bytes were cross-checked against the C declarations with a big-endian scalar-storage probe. The TI BIT writer independently specifies the MSB-first allocation rule. The analog display inverts `FloatToInt16` with `raw × MSB / 16384` where the firmware supplies a scale. This preserves the resolution of the transmitted integer. Firmware lookup tables are applied before encoding and are not applied again. The monitor leaves unverified units and inactive scales blank. It identifies the auxiliary fuel-temperature development increment and the ECAP tick-delta producer for `Fuel_Flow`.

Firmware references:

- [Sensor definitions and raw overlay](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Devices/EMSData/InputCCASenseBoard.h)
- [Frame constants](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Devices/CCASignalManagmentBoardDevice/CommunicationDevice.h)
- [Frame composition and CRC](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Managers/dmaOperation/SenseDataManager.c#L255-L320)
- [Analog routing and scales](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Managers/SenseManager/InputSignalConfig.c)
- [BIT mask positions](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Managers/BITManager/BITManager.c#L895-L919)

## Source and tests

| File | Role |
| --- | --- |
| `read_niu_spi.py` | Existing D2XX/MPSSE transport and CLI. An optional frame-size argument keeps the original 216-byte CLI behavior. |
| `acquisition.py` | Owns the FTDI handle on a worker thread and shares bounded capture state with the UI. |
| `packet_decoder.py` | Frame validation, optional one-bit correction and payload decoding. |
| `sensor_layout.py` | Schema for the verified firmware revision. Update field declarations, offsets and scaling here. |
| `niu_spi_gui.py` | Tkinter/ttk interface. |
| `test_niu_spi.py` | Offline decoder and mock transport tests. |

```cmd
py -m unittest -v
```
