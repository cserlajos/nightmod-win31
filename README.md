# Night Mode - Color Scheduler for Windows 3.1x ![App icon](res/MAIN.ICO)

 Night Mode is a small Windows 3.1 utility that switches your color scheme automatically between day and night, based on a monthly schedule.

It runs in the background as a minimized window. Every minute it checks the time against the schedule for the current month. When night begins, 
it saves your day colors and applies your night scheme. When day returns, it restores the day colors.

## Features

- Monthly night schedule, with separate start and end hours for each month.
- Night scheme chosen from the Control Panel color schemes. Edit the scheme name in `NIGHTMOD.INI`.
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

The project is built with Borland Turbo C++ for Windows, version 3.1.

 - Open `NIGHTMOD.PRJ` using `Project > Open project...`
 - Ensure that the target linker output is configured as `Windows EXE`, and the selected memory model is `Compact`, by checking `Options > Application options...`.

## Configuration

Edit `NIGHTMOD.INI` in the Windows directory to change:

- The night scheme name in `[NightScheme]`.
- The start and end hours for each month in `[Schedule]`, in the form `start,end`.
- Label translations can be edited in the `[i18n]` section.

## Examples

<div align="center">

<img src="docs/scrshot1.png" alt="Example of the high-color night mode, with the application running in the background" style="width: 800px;" />

_Example of the high-color night mode, with the application running in the background._

</div>