# Equipment ATP Manager for Python

This Windows desktop application uses the legacy CVI project at the repository root as the functional reference. It loads existing ATP test definitions and configuration files, presents each test and step, runs selected tests, and produces an operator report and a diagnostic log. The GUI uses the same Tkinter theme as the NIU workbench in `tools/niu_spi_ate_workbench_with_expander`.

## Start on Windows

Install **32-bit Python 3.10+** with Tcl/Tk enabled and the vendor's AIM or Excalibur driver/runtime. The app loads the supplied `api_mil.24.dll` or `Exc1553PxMs.dll` from the repository root. Keep the full checkout because the app also imports the shared Tkinter theme and the FTDI modules under `tools/`.

```powershell
cd equipment_atp_manager_python
py -3-32 app.py
```

The app reads the project-local `EQUIPMENT_ATP_MANAGER.cfg` and loads the files in its `[FILES]` section at startup. The supplied config points to the four XML files under `xml/`. Relative paths are based on the config folder. If a legacy path no longer exists, the app looks for the same filename under the local `xml/` folders.

## Load and run a project

1. Use **Load Project Files** to choose a different CFG and review or replace the test, ICD, shared-memory, and dashboard XML paths in one dialog. Choosing a CFG fills in its XML paths. Click **Load** to apply the selection for the current session. Edit `[FILES]` in the CFG to reuse those paths on startup.
2. In **MIL-STD-1553**, choose **AIM** or **Excalibur**, then select **Connect**. The app opens the live bus when you connect. **Receiving** means a reply has populated the signal store.
3. Select tests in **Test Plan** and choose **Run Selected**. Commands use live bench interfaces. Tests marked **Check setup** reference signals absent from the chosen shared-memory XML. Select the test to see those signals.
4. Review the run in **Results**. The app also writes a report and a timestamped log. Use **Output Folder** or `--output` to change the destination, which defaults to `output/` next to the app.

The pushed `Test_Sequence.xml` contains three tests. `T01` (Send SA2 5 Words) references seven signals absent from the pushed definition. Use the matching ICD and shared-memory files for that test, or leave it unselected when running the other two.

Optional CLI file overrides are `--config`, `--test`, `--icd`, `--shmem`, and `--led`.

## MIL-STD-1553 dashboard

The dashboard displays the XML's control labels and groups. Text mappings and numeric values remain visible. LED controls appear as squares. `oncolor` and optional `offcolor` come from `LedPanel` XML. A red active indicator defaults to green when clear, and other active colors default to red when clear. The default active color is green. Gray means there is no current value. Edit the dashboard XML and choose **Reload Dashboard** to apply changes.

Optional settings under `[MIL_STD_1553]` are `Driver=AIM` or `Driver=Excalibur`, `AimServer=<host>` (overrides the ICD IP), and `ExcaliburDevice=0` / `ExcaliburModule=<module>` (module defaults to the ICD value). The Excalibur binding uses one BC module at a time. AIM uses the ICD stream IDs. Both use the native board for periodic and acyclic scheduling. The Python store is process-local and populated by the vendor DLLs.

This covers the low-speed BC data-transfer profile in the supplied ICD. RT emulation, BC-to-RT mode codes, RT-to-RT, STANAG 3910 high-speed operation, and raw bus-monitor capture are outside this release.

## Diagnose AIM receive data

If some indicators stay gray, start the app from Command Prompt with the receive trace enabled.

```cmd
set ATP_AIM_RX_TRACE=1
py -3-32 app.py
```

Connect AIM and read the `AIM RX` lines in the same terminal. The trace reports per-transfer counters, AIM status words, and whether the app accepted a reply. For the VSM ICD, compare `Status_VSM` (SA2) with `Test Status` (SA3). The trace uses the existing transfer status reads and leaves the configured bus schedule and reply checks in effect.

## Adding an interface

- Add a panel and service for a long-running interface. Register its panel in `INTERFACE_PANELS` in `app.py`. `Mil1553Panel` shows how to load its project files, poll and stop its service, validate a test, and expose available test ports. The service and vendor driver can evolve independently of the Tkinter UI.
- Register additional XML inputs in `FILE_LABELS` when needed. The startup resolver and project picker use that same mapping.
- Add ATP command names to `commands.py`. A connected panel exposes handlers through `test_ports()`, while run-scoped devices are routed by `Bench` in `hardware.py`. The test runner handles sequencing, cancellation, and reports.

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
| MIL-STD-1553 and SHMEM | AIM and Excalibur native BC adapters, live word/bit decoding, cyclic/acyclic frames, SHMEM test commands, and XML dashboard | Verify Windows drivers, device/module or AIM stream settings, traffic timing, RT status handling, and crosspoint replies on both boards |
| Serial, ICD Ethernet and ARINC 429 | Pending | Requires separate implementation |
| Legacy ramp, square wave, and instrument tags for SWI/DMM/SIG | Visible in test review. Timing modes are pending. SWI/DMM/SIG entries are declared in the C command table without handlers in the main dispatcher | Requires the original timing fixtures or hardware conventions and working device handlers |

A missing device, unavailable native driver, or failed communication is surfaced in **Results** and the run files. The check limits are inclusive. An out-of-range scope reading fails the iteration, correcting a comparison result that the C scope handler did not assign.

## Verification

Run the regression tests from this folder.

```powershell
py -3 -m unittest -v
```

The tests cover config resolution, test execution, the 1553 codec, shared-memory flags, XML indicator formatting, and the native adapter call sequences with test doubles. These tests run without bench hardware.
