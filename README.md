# Night Mode - Color Scheduler for Windows 3.1x ![App icon](nightmod/res/MAIN.ICO)

 Night Mode is a small Windows 3.1 utility that switches your color scheme automatically between day and night, based on a monthly schedule.

It runs in the background as a minimized window. Every minute it checks the time against the schedule for the current month. When night begins, 
it saves your day colors and applies your night scheme. When day returns, it restores the day colors.

## Components

- **Night Mode Scheduler** (`nightmod\`): the scheduler application described in this document.
- **Control Panel applet** (`nightcpl\`): a settings panel that edits the `NIGHTMOD.INI` file used by Night Mode.
- `docs\`: documentation images.

## Features

- Monthly night schedule, with separate start and end hours for each month.
- Night scheme chosen from the Control Panel color schemes. Set the scheme name in the Control Panel applet or `NIGHTMOD.INI`.
- Day colors are backed up and restored when night ends.
- Shows the night start and end times in its window.
- Separate icons for the program, day, and night states.
- Only one instance can run at a time. Starting a second copy brings the first to the front.
- On first launch, creates `NIGHTMOD.INI` and adds a built-in dark night scheme to `CONTROL.INI`.
- Full support for internationalization - `NIGHTMOD.INI` allows the translation of all the labels present in the application to any language.

## Requirements

- Windows 3.1 or Windows for Workgroups 3.11.
- A 256-color or high-color display. A 256-color variant of the night scheme avoids dithering. (High-color recommended.)

## Building

Both projects are built with Borland Turbo C++ for Windows, version 3.1.

### Night Mode (`nightmod\`)

- Open `nightmod\NIGHTMOD.PRJ` using `Project > Open project...`
- Ensure that the target linker output is configured as `Windows EXE`, and the selected memory model is `Compact`, by checking `Options > Application options...`.

### Control Panel applet (`nightcpl\`)

- Open `nightcpl\NIGHTCPL.PRJ` using `Project > Open project...`.
- In `Options > Application...`, select `Windows DLL`.
- In `Options > Compiler > Code generation...`, select the `Compact` memory model.

### Installing the applet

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

On first launch, the application (or the applet) creates `NIGHTMOD.INI` with the default settings if it doesn't exist, and adds the night schemes to `[color schemes]` in `CONTROL.INI`.

### Translating

Opening the applet writes the English text for any of these keys that is missing or empty in the `[i18n]` section of `NIGHTMOD.INI` in the Windows directory. Edit the values there.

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