; Installer for 3-uzduotis
; Compile this file with Inno Setup Compiler.

[Setup]
AppName=3-uzduotis
AppVersion=3.0
AppPublisher=Rusne Staisiunaite
AppId={{C16C40C7-C941-49B2-BFF3-ADE1474BA19B}
DefaultDirName={autopf}\VU\Rusne-Staisiunaite
DefaultGroupName=VU Rusne-Staisiunaite
UninstallDisplayName=3-uzduotis
PrivilegesRequired=admin
OutputDir=installer
OutputBaseFilename=setup
Compression=lzma
SolidCompression=yes
ChangesEnvironment=no

[Files]
Source: "build\Release\studentu_programa.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autodesktop}\VU Rusne-Staisiunaite"; Filename: "{app}\studentu_programa.exe"
Name: "{autoprograms}\VU Rusne-Staisiunaite\3-uzduotis"; Filename: "{app}\studentu_programa.exe"
Name: "{autoprograms}\VU Rusne-Staisiunaite\Pasalinti 3-uzduotis"; Filename: "{uninstallexe}"

[Run]
Filename: "{app}\studentu_programa.exe"; Description: "Paleisti 3-uzduotis"; Flags: nowait postinstall skipifsilent
