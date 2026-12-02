; Wordstrike installer script (Inno Setup).
; To use it: build the Release version of the game (x64-Release in Visual Studio),
; then compile this script. The installer appears in installer\output.

#define MyAppName "Wordstrike"
#define MyAppVersion "1.0"
#define MyAppExe "wordstrike.exe"
; The Release files are in bin\Release with the Visual Studio generator,
; and directly in bin with the Ninja generator. Use whichever has the game.
#define ReleaseDir "..\out\build\x64-Release\bin\Release"
#if !FileExists(AddBackslash(SourcePath) + AddBackslash(ReleaseDir) + MyAppExe)
  #undef ReleaseDir
  #define ReleaseDir "..\out\build\x64-Release\bin"
#endif

[Setup]
AppId={{6B1F3A52-4D7E-4C8A-9E21-5F0B7A3C9D14}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
OutputDir=output
OutputBaseFilename=Wordstrike-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequiredOverridesAllowed=dialog
UninstallDisplayIcon={app}\{#MyAppExe}
WizardStyle=modern

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"

[Files]
Source: "{#ReleaseDir}\{#MyAppExe}"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#ReleaseDir}\*.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "runtime\*.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\resources\*"; DestDir: "{app}\resources"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExe}"; WorkingDir: "{app}"
Name: "{group}\Uninstall {#MyAppName}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExe}"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExe}"; Description: "Launch Wordstrike"; WorkingDir: "{app}"; Flags: nowait postinstall skipifsilent