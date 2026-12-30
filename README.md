# Night Mode - Color Scheduler for Windows 3.1x ![App icon](nightmod/res/MAIN.ICO)

 Night Mode is a small Windows 3.1 utility that switches your color scheme automatically between day and night, based on a monthly schedule.

It runs in the background as a minimized window. Every minute it checks the time against the schedule for the current month. When night begins, 
it saves your day colors and applies your night scheme. When day returns, it restores the day colors.

## Components

- **Night Mode Scheduler** (`nightmod\`): the scheduler application described in this document.
- **Control Panel applet** (`nightcpl\`): a settings panel that edits the `NIGHTMOD.INI` file used by Night Mode.
- **Shared library** (`nightlib\`): `NIGHTLIB.DLL`, used by both of the above. It handles `NIGHTMOD.INI`, the English label texts, the first-run setup and the built-in night schemes.
- **Installer** (`nightins\`): the Inno Setup script which builds `SETUP.EXE`, and the `README.TXT` and `LICENSE.TXT` it installs. `LICENSE.TXT` is a copy of [LICENSE](LICENSE).
- `docs\`: documentation images.

## Features

- Monthly night schedule, with separate start and end hours for each month.
- Night scheme chosen from the Control Panel color schemes. 
- The desired night scheme and the scheduling is configurable in a Control Panel applet.
- Day colors are backed up and restored when night ends.
- Shows the night start and end times in its window.
- Asks for confirmation before quitting when its window is closed. The uninstaller and the end of the Windows session stop it without asking.
- Separate icons for the program, day, and night states.
- Only one instance can run at a time. Starting a second copy brings the first to the front.
- On first launch, it automatically creates its default configuration in `NIGHTMOD.INI` and adds a built-in dark night scheme to `CONTROL.INI`.
- Full support for internationalization - `NIGHTMOD.INI` allows the translation of all the labels present in the application to any language.

## Requirements

- Windows 3.1 or Windows for Workgroups 3.11.
- A 256-color or high-color display. A 256-color variant of the night scheme avoids dithering. (High-color recommended.)

## Building

All projects are built with Borland Turbo C++ for Windows, version 3.1.

### Project paths

The `.PRJ` files store absolute paths, so they expect a particular setup.

The three module folders belong directly in the root of drive `C:`, not inside a repository folder:

| Repository folder | Location in Windows | Output folder |
| --- | --- | --- |
| `nightlib\` | `C:\NIGHTLIB` | `C:\NIGHTLIB\BIN` |
| `nightmod\` | `C:\NIGHTMOD` | `C:\NIGHTMOD\BIN` |
| `nightcpl\` | `C:\NIGHTCPL` | `C:\NIGHTCPL\BIN` |

The `BIN` folders aren't part of the repository, so create them if they're missing.

The projects also store the location of Turbo C++ itself, which is `D:\TCWIN`:

- Include directories: `D:\TCWIN\INCLUDE;D:\TCWIN\OWL\INCLUDE`
- Library directories: `D:\TCWIN\LIB;D:\TCWIN\OWL\LIB`

If your folders or your Turbo C++ installation are elsewhere, open each project and adjust the paths in `Options > Directories...`. Wherever you put the module folders, keep them next to each other, as both programs include a header from `nightlib`.

### Shared library (`nightlib\`)

- Open `nightlib\NIGHTLIB.PRJ` using `Project > Open project...`. The project consists of `SRC\NIGHTLIB.CPP`, `SRC\CONFIG.CPP` and `NIGHTLIB.DEF`.
- Verify that `Options > Application...` has `Linker Output` set to `Windows DLL`.
- Verify that `Options > Compiler > Code generation...` uses the `Compact` memory model.

The other two projects need no import library: their `.DEF` files list the functions they import from `NIGHTLIB.DLL`.

### Night Mode (`nightmod\`)

- Open `nightmod\NIGHTMOD.PRJ` using `Project > Open project...`
- Verify that `Options > Application...` has `Linker Output` set to `Windows EXE`.
- Verify that `Options > Compiler > Code generation...` uses the `Compact` memory model.

### Control Panel applet (`nightcpl\`)

- Open `nightcpl\NIGHTCPL.PRJ` using `Project > Open project...`.
- Verify that `Options > Application...` has `Linker Output` set to `Windows DLL`.
- Verify that `Options > Compiler > Code generation...` uses the `Compact` memory model.

### Installer (`nightins\`)

The installer is built with the 16-bit edition of [Inno Setup 1.2.16](https://files.jrsoftware.org/is/1.2/). Build the three projects first, keeping the `nightins` folder next to the three module folders (as `C:\NIGHTINS` with the project paths above). Then open `nightins\NIGHTMOD.ISS` in the Inno Setup compiler and compile it. This creates `nightins\OUTPUT\SETUP.EXE`.

## Installing

Before installing over an existing copy, exit the scheduler and close Control Panel. Then run `SETUP.EXE`. It:

- shows the license, which you have to accept to continue;
- installs `NIGHTMOD.EXE`, `README.TXT` and `LICENSE.TXT` to the chosen directory (default `C:\NIGHTMOD`);
- installs `NIGHTLIB.DLL` and `NIGHTCPL.CPL` to the Windows `SYSTEM` directory;
- adds Night Mode to the `run=` line of `WIN.INI`, so that it starts with Windows, and starts it right away;
- creates a Program Manager group with icons for the scheduler, the readme and the uninstaller.

Setup runs on Windows 3.1x only. It stops with a message on Windows 95 or later, and on any version of Windows NT.

Uninstalling closes the scheduler, restores the day colors if the night colors are active, removes Night Mode from `run=`, and deletes the installed files and `NIGHTMOD.INI`. Close Control Panel first. The night schemes stay in `CONTROL.INI`.

The installer and uninstaller change `run=` by running `NIGHTMOD.EXE /register` and `NIGHTMOD.EXE /unregister`. Other programs on the line are kept.

### Manual installation

Copy the built `NIGHTLIB.DLL` to the Windows `SYSTEM` directory. Both the scheduler and the applet need it. Before replacing it with a newer build, exit the scheduler and close Control Panel.

Copy the built `NIGHTCPL.DLL` to the Windows `SYSTEM` directory as `NIGHTCPL.CPL`, then reopen Control Panel.

## Configuration

The scheduler settings are changed from the Control Panel applet. Pressing OK notifies a running Scheduler, which reloads its settings and immediately switches to day or night colors as the new schedule requires. At night it also applies the selected night scheme again. Restart the Scheduler after editing `NIGHTMOD.INI` by hand.

### Control Panel applet

The applet appears in Control Panel and provides these settings:

- Night scheme, chosen from a drop-down list of the color schemes in `CONTROL.INI`.
- Night start and end hour (0..23) for each month, with up/down arrows.
- Rejects a month whose start and end hours are the same.
- All labels can be translated in `NIGHTMOD.INI`.

### NIGHTMOD.INI sections

The applet writes `NIGHTMOD.INI` in the Windows directory. It contains these sections:

- `[NightScheme]`: the name of the night scheme. It must match a scheme in the `[color schemes]` section of `CONTROL.INI`.
- `[Schedule]`: the start and end hour for each month, in the form `start,end`. The month keys always stay in English.
- `[i18n]`: the translated labels. See Translating below.

The application (when it starts or reloads its settings) and the applet (when its dialog opens) create `NIGHTMOD.INI` with all the default settings if it doesn't exist. In an existing file, they give any missing or empty entry its default, and leave the other values alone. The exception is an empty `Name` in `[NightScheme]`: it's kept, and the scheduler reports the night scheme as undefined.

When `NIGHTMOD.INI` doesn't exist, the night schemes are also added to `[color schemes]` in `CONTROL.INI`. They aren't restored while the file exists.

### Translating

The `[i18n]` section of `NIGHTMOD.INI` in the Windows directory holds the keys below, with their English text until you edit them. The scheduler also uses `NightStartLabel`, `NightEndLabel`, `UndefinedNightSchemeMsg` and `QuitConfirmMsg`. The Yes and No buttons of the quit confirmation come from Windows, in its own language.

| Key | English text |
| --- | --- |
| `WindowTitle` (shared with the application) | Color Scheduler |
| `AppletDescription` (up to 63 characters) | Adjust options for the night mode color scheduler. |
| `NightSchemeGroup` | Night Scheme |
| `ScheduleGroup` | Schedule |
| `StartHeader` | Start |
| `EndHeader` | End |
| `OkButton` | OK |
| `CancelButton` | Cancel |
| `NoSchemeMsg` | Choose a night scheme. |
| `InvalidHourMsg` | Enter an hour from 0 to 23. |
| `SameHoursMsg` | The night start and end hours cannot be the same. |
| `SaveFailedMsg` | The settings could not be saved to nightmod.ini. |
| `SchemeHint` (one line) | Use the Color settings to edit the scheme. |
| `ScheduleHint` (up to two lines) | Set the night start and end for each month in a 24 hr format. |
| `January` ... `December` | January ... December |

`WindowTitle` is limited to 31 characters in Control Panel.

## Examples

<div align="center">

<img src="docs/scrshot1.png" alt="Example of the high-color night mode, with the application running in the background" style="width: 800px;" />

_Example of the high-color night mode, with the application running in the background._

</div>