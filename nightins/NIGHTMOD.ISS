; Installer for Night Mode, for the 16-bit edition of Inno Setup 1.2.16.
; Build the three projects first. SETUP.EXE is written to the OUTPUT folder.

[Setup]
Bits=16
AppName=Night Mode
AppVerName=Night Mode 1.0
DefaultDirName=C:\NIGHTMOD
DefaultGroupName=Night Mode
LicenseFile=LICENSE.TXT
; Only Windows / WfW 3.1x is supported
MinVersion=3.1,0
OnlyBelowVersion=4.0,0

[Files]
Source: "..\nightmod\bin\nightmod.exe"; DestDir: "{app}"
Source: "..\nightlib\bin\nightlib.dll"; DestDir: "{sys}"
Source: "..\nightcpl\bin\nightcpl.dll"; DestDir: "{sys}"; DestName: "nightcpl.cpl"
Source: "README.TXT"; DestDir: "{app}"
Source: "LICENSE.TXT"; DestDir: "{app}"

[Icons]
; The uninstall icon is added by Setup itself.
Name: "{group}\Night Mode"; Filename: "{app}\nightmod.exe"
Name: "{group}\Readme"; Filename: "{win}\notepad.exe"; Parameters: "{app}\readme.txt"

[Run]
; Adds Night Mode to run= in WIN.INI and starts it. An [INI] entry would overwrite the whole line.
Filename: "{app}\nightmod.exe"; Parameters: "/register"; Flags: nowait

[UninstallRun]
; Runs before any file is removed: closes the scheduler, restores day colors and leaves run=.
Filename: "{app}\nightmod.exe"; Parameters: "/unregister"

[UninstallDelete]
Type: files; Name: "{win}\nightmod.ini"
