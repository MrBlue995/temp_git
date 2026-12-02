# GPIO Workbench

A standalone Python/Tkinter controller for one MCP23S17 on an FT2232 SPI channel. The hardware path goes directly from Python through FTDI D2XX to MPSSE. It uses the pin names, SPI frames, probe and verified writes from the repository’s `src/manager/drv_SerialToSpi.c` and the test-step attributes from `src/manager/mng_Xml.c`.

## Start

Use Python 3.9 or later with Tkinter. Hardware mode requires Windows and the [FTDI D2XX driver](https://ftdichip.com/drivers/d2xx-drivers/) of the same architecture as Python. Simulation also works on Linux and macOS with Tkinter installed. The app uses the Python standard library.

From the repository root, run

```sh
python python_gpio/app.py
```

The app opens disconnected in **Simulation**. Click **Connect**, set **GPIOA0** to **High** and check for **OUT 1**. Choose **Input** to return it to input mode. **Refresh readings** samples the direction and GPIO registers on both ports. Simulated inputs read low. Simulation starts from reset on every connection.

## Connect a board

Use one MCP23S17 in BANK=0 (its reset configuration) on CS. Use compatible I/O voltages, a common ground, a powered expander, and an inactive high RESET. Strap A2, A1 and A0 to definite levels. Match the GUI address to their binary value, A2 most significant.

| FT2232 channel pin | MCP23S17 signal |
| --- | --- |
| D0 | SCK |
| D1 | SI (MOSI) |
| D2 | SO (MISO) |
| D3 | CS, active low |
| GND | VSS |

Select **Hardware**, then **Find adapters**. Choose the location ID of the wired MPSSE channel and the expander address before clicking **Connect**. The project defaults are location `0x141` and address `0`. FT2232H supports MPSSE on A or B. Use channel A on FT2232C/D. Close the ATP manager if it has the same USB interface open.

Connect sets SPI mode 0, MSB first, at 100 kHz. The probe enables hardware addressing and verifies the mirrored IOCON register. Setting an output updates the latch before changing direction, preserves adjacent bits and compares the measured GPIO level to the request. A failed transfer or verification stops the sequence and disconnects. Disconnecting or stopping leaves completed pin settings in effect while the expander remains powered.

## XML reference

The bundled `gpio_reference.xml` contains two example tests. With the app disconnected, use **XML sequence → Open XML** to load another file. Loading validates the whole file and sets the adapter fields. Connect, choose a test, inspect its steps, then use **Run selected step** or **Run test**. The latter runs the selected test in document order and honors its iteration count and each post-delay. **Stop** cancels future steps. A USB operation already in progress finishes.

Each root child is a test. Each test child is a one-shot step, using the ATP project's case-sensitive attributes. For example,

```xml
<TestScript LocationId="0x141" GpioExpanderAddress="0">
  <Test Name="Drive B3" NumIterations="1">
    <Step Port="SERIAL_TO_SPI" Cmd="SET_GPIO" SignalName="GPIOB3"
          Data="1" PostDelayMs="100"/>
  </Test>
</TestScript>
```

`LocationId` and `GpioExpanderAddress` are optional root attributes specific to this app. Omit them to use the project defaults. `SignalName` accepts GPIOA0 through GPIOA7 and GPIOB0 through GPIOB7. `Data` is 0 or 1. `PostDelayMs` defaults to 0 and `NumIterations` to 1. Omit `Ramp` and `Period` or set them to zero. Files containing commands from other ATP instruments are rejected before execution.

## Verify

From `python_gpio/`, run `python -m unittest discover -s tests -v`. The tests use simulated SPI transactions and require no board.
