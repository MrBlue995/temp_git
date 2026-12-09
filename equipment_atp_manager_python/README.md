# Equipment ATP Manager for Python

This Windows desktop application uses the legacy CVI project at the repository root as the functional reference. It loads existing ATP test definitions and configuration files, presents each test and step, runs selected tests, and produces an operator report and a diagnostic log. The GUI uses the same Tkinter theme as the NIU workbench in `tools/niu_spi_ate_workbench_with_expander`.

## Start on Windows

Install **Python 3.10 or later** with Tcl/Tk enabled. Run these commands in PowerShell from the repository root.

```powershell
cd equipment_atp_manager_python
py -3 -m tkinter
py -3 app.py
```

The Tkinter command opens a small test window. Close it before launching the app. Python's standard library supplies all dependencies for offline use. Keep the full repository checkout available because the app imports the theme and FTDI code from the sibling NIU workbench.

To load a configuration and the hardware-free demo at startup, run the following command.

```powershell
py -3 app.py --config ..\EQUIPMENT_ATP_MANAGER.cfg --test examples\operator_demo.xml
```

Use `--output <folder>` or the **Output Folder** control to choose a writable destination. The default is `equipment_atp_manager_python/output`.

## Operator workflow

1. **Load Configuration** to read an existing `.cfg`. The app opens its configured `TestFile` when available. Use **Load Test XML** or choose the file in the **Configuration** tab if the path needs replacing.
2. Review the tests and individual steps in **Test Plan**. Click the checkbox column or press Space on the selected row to include it. Verify the part number, serial number, and operator before running.
3. Choose **Run Selected**. The app follows file order, repeats each test according to `NumIterations`, and ends the run after a failed iteration of a fatal test. Respond to manual steps with **Pass** or **Fail**. **Stop** interrupts waiting and takes effect at the next device I/O boundary.
4. Review the captured values and outcomes in **Results**. Each run writes a text report under `Report/` and a timestamped diagnostic file under `log/`. Reports preserve the ATP metadata, iteration headings, notes, check results, and overall outcomes. Treat the Python reports as a new format if a downstream tool requires exact legacy formatting.

The app starts offline and never auto-starts interfaces. In live mode, selected unsupported commands block the run before the first device connection. Turning on **Enable live hardware** permits commands in selected tests to access the configured bench during a run. GPIO output states, PSU outputs, and relay states follow the test commands. The app does not add an automatic power-off or switch-reset sequence. Use the bench's usual shutdown procedure after a stopped or failed test.

## Existing files

- The four supplied ATP `.cfg` files all reference test, shared-memory, ICD, and LED XML outside this repository. Supply those original files to test project-specific coverage. Configuration shows the resolved paths and lets you browse to replacements without rewriting the `.cfg`.
- Test XML supports both the legacy session with nested tests and the workbench's direct `Step` form. Session metadata and all step attributes remain visible. Legacy files can contain commands listed in [commands.py](commands.py). Unsupported commands are visible and cannot yield a passing run.
- Shared-memory, ICD, and LED definitions can be opened as XML from **Configuration**. The Python release does not use them to drive a bus or populate a live LED/decoded-signal view.

## Shared-memory simulation

Launch with `py -3 app.py --simulate-shmem` to exercise shared-memory steps offline. Select an existing `ShMemFile` from the configuration or browse for it under **Configuration**. The app creates a fresh local byte store for each run and applies XML defaults. It supports `SET`, `GET`, `CHECK`, `ASK_C`, `ASK_R`, and `SET_ALL_DIO` in simulation. The header and report identify the simulation, and live hardware is disabled in this mode.

## Command and interface coverage

| Legacy workflow or interface | Python coverage | Bench work |
| --- | --- | --- |
| Test selection, iterations, fatal abort, manual prompts, waits, notes, report and log | Implemented | Confirm operator acceptance and any downstream report parser requirements |
| Ethernet PSU | Primary and secondary output, voltage, current read/check. Uses `PSU_SETTINGS` and requires `INSTRUMENTS / PSUEnable=1` | Check both configured addresses, response termination, and in-range and out-of-range readings |
| Ethernet oscilloscope | Timebase, channel and trigger setup, acquisition and measurement read/check using the legacy TCP dialect | Confirm the prompt terminator and acquisition/measurement behavior on the target scope |
| FTDI D2XX GPIO | Legacy `SERIAL_TO_SPI/SET_GPIO` and workbench `GPIO_EXPANDER/SET_GPIO` through the MCP23S17 | Confirm each target pin's direction and readback. Install the system D2XX driver matching Python's architecture and set `SERIAL_TO_SPI / LocationId` |
| FTDI D2XX NIU SPI | Workbench `FT2232/SET` and `CHECK` through its 119-word adapter | Confirm profile, valid RX/CRC, and TX-to-RX exchange. Optional config keys in `SERIAL_TO_SPI` are `NIUChipSelect` (default 0) and `NIUClockKHz` (default 1000). A suite with a selected SET enables cyclic TX with initially zeroed fields when the NIU session opens. |
| Pickering matrix and relay | Opens addressed cards and routes the existing slash-separated fields to the native API | Use the vendor driver and **32-bit Python** for the supplied DLL. Confirm bus/slot, matrix and relay operations, and resulting state after card close |
| Excalibur discrete power | `POWER_ON` / `POWER_OFF` via the C project's device 0, module 2, output 6 | Use the vendor driver and **32-bit Python** for the supplied DLL. Confirm card type, wiring, polarity, and state on exit |
| SHMEM and live ICD bus services | SHMEM commands run in simulation. Live shared memory, serial, legacy ICD Ethernet, ARINC 429, and MIL-STD-1553 bus control/monitoring are pending | Implementation and validation against the original ICD and hardware are still required |
| Legacy ramp, square wave, and instrument tags for SWI/DMM/SIG | Visible in test review. Timing modes are pending. SWI/DMM/SIG entries are declared in the C command table without handlers in the main dispatcher | Requires the original timing fixtures or hardware conventions and working device handlers |

A missing device, unavailable native driver, or failed communication is surfaced in **Results** and the run files. The check limits are inclusive. An out-of-range scope reading fails the iteration, correcting a comparison result that the C scope handler did not assign.

## Verification

Run the offline checks from this folder.

```powershell
py -3 -m unittest -v test_offline
```

The tests cover all supplied configuration and NIU workbench XML files, manual prompts via a test callback, iteration and fatal behavior, cancellation, unavailable hardware, report/log content, shared-memory simulation, and simulated PSU and scope replies. These tests require no physical bench.
