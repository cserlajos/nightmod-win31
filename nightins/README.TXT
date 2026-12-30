NIGHT MODE 1.0 - Color Scheduler for Windows 3.1x
=================================================

Night Mode switches your Windows color scheme between day and night,
following a schedule you set for each month.


HOW IT WORKS
------------

The scheduler starts with Windows and runs as a minimized window.
Every minute it checks the time against this month's schedule.

- When night begins, it saves your day colors and applies the night
  color scheme.
- When day returns, it restores your day colors.

To keep the scheduler running, minimize its window. If you close the
window, it asks whether to quit. After you choose Yes, the colors stay
as they are until you start it again from the "Night Mode" icon.


SETTINGS
--------

Open Control Panel and double-click "Color Scheduler". There you can:

- choose the night color scheme;
- set the night start and end hour (0 to 23) for each month.

Press OK to apply the changes right away.

The default night scheme is "Night Mode". On a 256-color display,
choose "Night Mode (256 colors)". You can edit these schemes, or
create your own, with Color in Control Panel.


TRANSLATING (i18n)
------------------

The texts of the scheduler and the settings window can be shown in
your own language. Open NIGHTMOD.INI in your Windows directory and
edit the values in the [i18n] section. Change only the text to the
right of the "=" sign.

Do not translate the month names in the [Schedule] section.
Keep WindowTitle within 31 characters.

Afterwards, close the scheduler and start it again, and reopen
Control Panel.


INSTALLED FILES
---------------

In the Night Mode directory (default C:\NIGHTMOD):

  NIGHTMOD.EXE   The scheduler
  README.TXT     This file
  LICENSE.TXT    The license
  UNINS000.EXE   The uninstaller
  UNINS000.DAT   Uninstall information
  UNINS000.MSG   Uninstaller messages

In the Windows SYSTEM directory:

  NIGHTLIB.DLL   Library shared by the scheduler and the settings
  NIGHTCPL.CPL   The "Color Scheduler" Control Panel settings

In the Windows directory:

  NIGHTMOD.INI   Settings and texts, created when Night Mode first
                 runs

Setup also adds Night Mode to the run= line of WIN.INI, adds the
night color schemes to CONTROL.INI and creates a Program Manager
group.


UNINSTALLING
------------

Close Control Panel, then use the "Uninstall Night Mode" icon.

This stops the scheduler, restores your day colors if the night colors
are active, and removes the files listed above and the run= entry.
The night color schemes remain in CONTROL.INI.
