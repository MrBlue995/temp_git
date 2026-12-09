# NIU Signal ATE

The monitor acquires raw SPI replies from the NIU over FTDI D2XX/MPSSE and displays the named firmware signals from verified PrivateNIU frames.

The workbench is a standalone light-theme variant of the ATE. Automated Testing has a session summary and a collapsible details panel. RX and TX use sidebar navigation and signal search. The RX Built-In Test and Peripheral Faults views also offer a fault filter. TX Active Value shows the bytes from the last completed local exchange. Valid edits still take effect on the next transfer.

Use **SPI Setup** in the header to reveal or hide the configuration from any tab. Expand an executed test to read each step’s port, command, signal, and requested value. **Export test report** writes a local CSV of the loaded tests and recorded step results.

## Install and launch

1. Use Windows with CPython 3.10 or later. Include **Tcl/Tk and IDLE** in the Python installation. The NIU, GPIO and Ethernet workflows use Tkinter and the standard library. USB generator control additionally requires PyVISA.
2. Install the FTDI D2XX driver for your adapter. The reader loads the system `ftd2xx.dll`. Python and the loaded DLL must have matching architectures.
3. Extract the entire folder, then open CMD in the folder containing `niu_spi_gui.py`. Use the adapter location and chip select from your bench setup.

```cmd
py -m tkinter
py niu_spi_gui.py --location 0x131 --cs 0
```

The first command opens Python's Tk test window. Close it before launching the monitor. Use **Start** to begin communication and **Stop** before changing the capture settings. The FTDI must be the sole SPI master on the bench. As with the original reader, the outgoing SPI bytes are zero, which the NIU sees as an invalid control frame. Closing the monitor waits for the current D2XX call to finish and releases the adapter.

## Siglent SDG3000X signal generator

Open **Signal Generator** after **GPIO Expander** in the tab bar. The generator connects independently of the NIU's **Start** and **Stop** buttons.

- **Ethernet** uses raw SCPI over TCP. Enter the instrument's LAN IP and SCPI port (default **5025**), then select **Connect**. Ethernet needs no VISA installation.
- **USB** uses the instrument's USB device port with a data cable. On Windows, install a VISA runtime such as **NI-VISA** with USBTMC support and use matching Python/VISA architecture. Install the Python package with `py -m pip install pyvisa`. Select **USB**, click **Scan USB**, select the instrument resource and click **Connect**.

Connect verifies the SDG3000X identity and reads both channels. Enter a frequency in Hz, amplitude in Vpp and phase in degrees (0–360), then click the channel's **Apply** button. Instrument limits depend on the model and current output configuration. The app displays instrument readback after Apply and reports differences from the request. Use the channel's **Output** selector to switch that channel immediately. Use **Read back** to refresh both channels after changes from the front panel. Turn off channel tracking and frequency, phase and amplitude coupling on the instrument to apply settings independently.

Disconnecting or closing the app leaves the generator outputs in their current states. The generator controls are manual. The XML test runner continues to support its existing NIU and GPIO commands.

The SCPI reference is the Siglent SDG3000X Programming Guide, sections 3.1.1, 3.2, 3.5.4 and 3.6.1.

## MCP23S17 expander on the shared SPI bus

This variant uses the same FT2232 channel and D2XX handle for both devices. For an FT2232H Mini Module using channel A, connect expander SCK to CN2-7, SI to CN2-10, SO to CN2-9, ground to CN2-2, and expander /CS to CN2-13 (CS2). Keep the NIU’s existing CS on CN2-12 if using CS0. Verify compatible logic levels and that both devices release MISO when deselected. ADD0 requires all three MCP23S17 address straps low.

Open **GPIO Expander** after clicking **Start**. Select address 0 and CS2 for the example wiring. **Initialize** verifies the device and reads its input directions and GPIO states. It makes no latch or direction writes. Use the expander’s reset-default BANK=0 configuration before connecting this software. The Port A and Port B cards show the last verified level and direction. Once a pin has readback, its toggle requests the opposite level, enables the output, and verifies the GPIO state. Click **OUT** to release a pin to input, or **IN** to drive its currently sampled level. Both actions verify the new direction. **Refresh** samples both ports. An XML `SET_GPIO` initializes and verifies its target automatically on first use, so opening the GPIO Expander tab or clicking Initialize beforehand is optional. No GPIO register commands run when the ATE opens or starts acquisition. Stop/close leaves the expander’s last programmed state in place. Use external CS pull-ups and any fail-state hardware your bench requires.

The acquisition worker serializes all requests and reserves the NIU chip select. Both devices use mode 0, MSB first. GPIO runs at 100 kHz between NIU exchanges, then the worker restores NIU SCLK. If an expander register or readback check fails, the specific operation fails and NIU polling continues. After a GPIO transport error the worker restores idle selects, clears the FTDI buffers, and synchronizes MPSSE. A failure to restore the bus stops acquisition. Long I/O faults can temporarily delay the target 5 Hz NIU cadence.

```xml
<Step Port="GPIO_EXPANDER" Cmd="SET_GPIO" SignalName="ADD0CS2GPIOA7" Data="1" PostDelayMs="500"/>
```

The syntax supports ADD0–7, CS0–4 except the active NIU CS, ports A/B and pins 0–7. Data must be 0 or 1. Manual GPIO operations cannot overlap an automated run. Test results record the verified GPIO level. A subsequent NIU CHECK waits for a valid reply from an exchange that completes after the GPIO settling delay.

### Bench validation

1. Start the workbench with the NIU connected and verify its RX counters. Bring up the MCP23S17 with GPA7 unloaded, then select **GPIO Expander → Initialize**. Verify that initialization leaves pin directions and levels unchanged.
2. Drive GPA7 HIGH then LOW and compare the readback with a meter or analyzer. Check that the NIU and expander chip selects are never low together, and that NIU SCLK returns to its configured value after GPIO work. Verify the NIU Valid counter continues to rise.
3. Run only the desired cases from `tests/GpioExpanderBench.xml`. These sample cases drive GPA7 and include an example check of Spark A at 0 Hz. Adjust expected values to match your bench. Both sample tests leave GPA7 low when they complete. If an automated run is stopped or fails midway, verify the output explicitly.

## Automated Testing

The application opens on **Automated Testing**. The monitor loads all XML files from the `tests/` folder next to the application at startup in filename order. Start SPI communication, select the test cases, and click **Run Selected Tests**. Use **Load XML** for files elsewhere. A flat `TestSession` with direct `Step` children loads as one case named after the file. A grouped session loads each `<Test Id="…" Name="…" NumIterations="1" FatalError="0">` as its own selectable case in file order. Repeated IDs are allowed. `NumIterations` repeats that case’s steps (`1` by default), and `FatalError="1"` stops the run on the first failure in that case. Expand a case to inspect its step results. **Stop Execution** aborts the active run while SPI continues. **Stop on Failure** ends the run at its first failing step. Remaining cases stay pending.

The files in `tests/` include a SET followed by a CHECK, a standalone raw discrete CHECK, and a multi-test FT2232 session. Their expected values describe example bench conditions and may need to change for your setup.

- `Port="FT2232"` uses the active adapter. `SET` requires the 119-word bidirectional profile. It uses the same native numeric values as the TX editor.
- `CHECK` compares exactly against the latest valid, eligible RX frame. It defaults to engineering values where a scale is defined and to raw values otherwise. Add `ValueMode="raw"` to check the wire integer. If a name is ambiguous, use its full path, for example `inputAnalog.Trbn_Vibr_Sensor.Ampl_NG_Speed`.
- After `SET`, the worker waits for the exchange that actually includes that TX update. A following `CHECK` then requires a valid frame from a strictly later exchange. `PostDelayMs` runs after each step. An exchange wait times out after three seconds.
- A SET pass confirms that the updated frame completed a local SPI exchange. The protocol provides no NIU command acknowledgment. Manual TX editing is locked during a test run so it cannot overwrite XML changes. The TX tab mirrors updates as they are queued.

## Monitor

- **Raw SPI Console** starts collapsed. Click its button to expand or collapse it. The expanded console shows the local receipt timestamp with milliseconds, byte count and literal hex bytes for each displayed transfer. Pause freezes the console alone. Resume starts showing new transfers and Clear removes the visible history and pending console entries.
- **Decoded sensor data** updates from the latest accepted packet. The Analog Inputs tab includes nested vibration sensors and velocimeter fields. Separate tabs cover Discrete Inputs, Built-In Test and Peripheral Faults. Values reflect the last accepted frame, identified by sequence and time. **Byte / bit** refers to the offset within the SPI payload and the bit index within its C storage word.
- **RX Count** counts full transfers returned by D2XX. **Valid** includes CRC-checked recovered frames, and **Invalid** counts frames rejected by the decoder. **TX Count** and **Errors** count completed and failed control exchanges as observed by the PC. Transport failures appear in the diagnostic message.
- **SCLK (kHz)** controls the FTDI bit clock and defaults to 1000 in the monitor. Stop acquisition before entering a new value. The monitor shows the clock produced by the divisor, rounded down to the nearest supported frequency. For example, 500 and 1000 kHz are exact, while a request for 8000 kHz produces 7500 kHz. The monitor schedules both RX-only polling and full-duplex control exchanges at 5 Hz. The raw reader CLI also accepts `--clock-khz 500`.
- The raw display retains 500 lines. An acquisition queue holds up to 128 pending console frames. Pausing discards console entries without affecting acquisition, validation or the signal table.

## Frame profiles and the bench capture

The monitor defaults to **119 payload words** (254 bytes) with **1-bit recovery enabled**. When a frame starts with `2D 2D` or `AD 2D`, the decoder inspects the header after discarding the extra leading sample. A shifted frame is accepted only when all header fields and the 15 captured CRC bits match. The final CRC bit is outside the capture. The raw console always displays the original bytes.

The bench capture advertises 119 payload words. The monitor displays the named fields from the reference `inputSensor_t` layout, with extra raw words visible in the hex console. To test the 216-byte reference frame, or require an unshifted frame with a full CRC, use the launch flags individually or together:

```cmd
py niu_spi_gui.py --location 0x131 --cs 0 --payload-words 100 --no-bit-recovery
```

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
| 112–199 or 112–237 | Remaining transmitted raw overlay | Uninterpreted, covered by the frame CRC |

The schema reads scalars in big-endian byte order. The offsets and representative bitfield bytes were cross-checked against the C declarations with a big-endian scalar-storage probe. The TI BIT writer independently specifies the MSB-first allocation rule. The analog display inverts `FloatToInt16` with `raw × MSB / 16384` where the firmware supplies a scale. This preserves the resolution of the transmitted integer. Firmware lookup tables are applied before encoding and are not applied again. The monitor leaves unverified units and inactive scales blank. It identifies the auxiliary fuel-temperature development increment and the ECAP tick-delta producer for `Fuel_Flow`.

Firmware references:

- [Sensor definitions and raw overlay](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Devices/EMSData/InputCCASenseBoard.h)
- [Frame constants](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Devices/CCASignalManagmentBoardDevice/CommunicationDevice.h)
- [Frame composition and CRC](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Managers/dmaOperation/SenseDataManager.c#L255-L320)
- [Analog routing and scales](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Managers/SenseManager/InputSignalConfig.c)
- [BIT mask positions](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Managers/BITManager/BITManager.c#L895-L919)

## Source and tests

### Bidirectional bench operation

Open **Processing → Signal (TX)** to edit outgoing values. On the 119-word profile, **Start** begins full-duplex cyclic TX at 5 Hz. Valid edits take effect on the next transfer. Incomplete or invalid input leaves the last valid payload active. The main **Stop** button stops both directions. Enable **TX** in the raw console to inspect encoded MOSI frames.

The TX editor uses numeric inputs because this source snapshot declares numeric types and supplies no corresponding enums, Boolean definitions, engineering units, or application ranges for these fields. Integers accept decimal or `0x` hex. Values must fit unsigned 16-bit, unsigned 32-bit, or finite IEEE-754 binary32 as applicable.

| Payload offset | Reference member | Type |
| --- | --- | --- |
| 0, 2 | `eti`, `engineMode` | `uint16_t` |
| 4, 6 | `spare1[2]` | `uint16_t[2]` |
| 8 | `ibitCommand` | `uint16_t` |
| 10–11 | Alignment padding | Zero |
| 12, 16 | `np`, `ng` | `float32_t` |
| 20–59 | `spare2[10]` | `uint32_t[10]` |
| 60–69 | `command1` through `command5` | `uint16_t` |
| 70 onward | Structure tail padding and unused overlay | Zero |

`outputSense_t` is a union of that anonymous struct and `uint16_t rawData[119]`. A local C layout probe checks the offsets and alignment against the reference declarations. The Processing master sends header words `5A5A 0001 0002 0002`, payload word count, and a 32-bit sequence number as high and low words. Big-endian payload bytes follow. The final CRC-16 uses seed `0xFFFF` and reflected polynomial `0xA001` over the header and payload. The FTDI holds nCS for the complete transfer and preserves the existing nCS-to-clock settling step. Sensor reception and its optional one-bit correction run on the same exchange. Outgoing control words are sent in their original encoded bit positions.

The NIU checks hardware error flags, header, version, type, direction, payload length, sequence, and CRC. Nearby duplicate or backward sequence numbers are rejected by the reference's 16-count window, with a special case for sequence zero. The sender advances its counter after each locally completed control exchange. The reference copies RX bytes into `gOutputSense.rawData` even on validation failure. Only accepted frames update the last-valid frame, increment `validFrameCount`, and call `setProcessingDataInput` to populate `provaInput`. The available source shows this storage step and does not establish command effects or an acknowledgment in the sensor packet.

The checked-in frame constants specify 100 payload words, but `setProcessingDataInput` copies 119 words from the frame's payload pointer. This can read 36 bytes past the 100-word receive buffer on accepted frames. The 100-word GUI profile therefore supports sensor polling. Live TX uses the 119-word bench profile. A 119-word sensor capture establishes the frame size for reception; acceptance of 119-word control frames remains a hardware check.

### Verify on the bench

1. Use an isolated bench with the FTDI as the sole master. Confirm normal 119-word sensor reception.
2. Leave command fields at zero. Put a distinctive test value such as `0x1234` in `spare1[0]` and enable the raw console’s **TX** filter. Inspect nCS, SCLK, MOSI and MISO. The MOSI frame should be 254 bytes, with `12 34` at frame bytes 18–19 (zero-based).
3. Use your existing NIU debugger or diagnostic instrumentation to inspect `senseDataManagerGetDiagnostics` and `senseDataManagerCopyLastRxFrame`. The last-valid frame should contain the test value and the sent sequence, and `validFrameCount` should increase. Normal zero-MOSI polling may replace `lastRxStatus` and `gOutputSense.rawData` before you inspect them. The last-valid frame and `provaInput.rawData[2]` are better evidence of acceptance. In cyclic mode, verify the accepted count and sequence advance at your selected cadence.

The console's RX and TX filters affect display only. **TX ctrl** is an encoded control frame and **TX poll** is ordinary zero-MOSI clocking. TX counters report only the PC-side result. Use the NIU diagnostics to confirm acceptance.

- [Control overlay](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Devices/EMSData/InputCCASenseBoard.h#L17-L37)
- [Processing-side frame composition](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Devices/CCASignalManagmentBoardDevice/CommunicationDevice.c#L83-L134)
- [NIU validation and receive storage](https://github.com/MrBlue995/PrivateNIU/blob/3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758/Source/Managers/dmaOperation/SenseDataManager.c#L115-L181)

### Python modules

| File | Role |
| --- | --- |
| `read_niu_spi.py` | Existing D2XX/MPSSE transport and CLI. An optional frame-size argument keeps the original 216-byte CLI behavior. |
| `acquisition.py` | Owns the FTDI handle on a worker thread and shares bounded capture state with the UI. |
| `packet_decoder.py` | Frame validation, optional one-bit correction and payload decoding. |
| `sensor_layout.py` | Schema for the verified firmware revision. Update field declarations, offsets and scaling here. |
| `tx_encoder.py` | Reference control layout, numeric validation and frame serialization. |
| `tx_panel.py` | TX editor, controls and packet display. |
| `niu_spi_gui.py` | Tkinter/ttk interface. |
| `test_niu_spi.py` | Offline decoder and mock transport tests. |

```cmd
py -m unittest -v
```
