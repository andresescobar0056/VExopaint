; VExoPaint Windows x64 Professional Installer (Inno Setup 6)
; NOTE: Unsigned installer unless a valid Authenticode certificate is configured.

#define MyAppName "VExoPaint"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "VExoPaint Studio (GPL-3.0-or-later)"
#define MyAppExeName "VExoPaint.exe"
#define SourceDir "F:\VExoPaint-dev\dist\VExoPaint"
#define OutputDir "F:\Discord\VExoPaint\release"

[Setup]
AppId={{9F4E2B61-7B2C-4E19-A4C8-82F3D19B5C01}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion} (x64)
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
LicenseFile=F:\Discord\VExoPaint\LICENSES.md
OutputDir={#OutputDir}
OutputBaseFilename=VExoPaint_Setup_x64
Compression=lzma2/ultra64
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern
ChangesAssociations=yes
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
UninstallDisplayIcon={app}\bin\{#MyAppExeName}
VersionInfoVersion={#MyAppVersion}.0
VersionInfoCompany={#MyAppPublisher}
VersionInfoDescription=VExoPaint Digital Illustration, Comic, 3D & Animation Studio (x64)

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"
Name: "associatevexo"; Description: "Associate .vexo native documents with VExoPaint"; GroupDescription: "File Associations:"

[Files]
Source: "{#SourceDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\bin\{#MyAppExeName}"
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\bin\{#MyAppExeName}"; Tasks: desktopicon

[Registry]
Root: HKA; Subkey: "Software\Classes\.vexo"; ValueType: string; ValueName: ""; ValueData: "VExoPaint.Document"; Flags: uninsdeletevalue; Tasks: associatevexo
Root: HKA; Subkey: "Software\Classes\VExoPaint.Document"; ValueType: string; ValueName: ""; ValueData: "VExoPaint Native Document"; Flags: uninsdeletekey; Tasks: associatevexo
Root: HKA; Subkey: "Software\Classes\VExoPaint.Document\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\bin\{#MyAppExeName},0"; Tasks: associatevexo
Root: HKA; Subkey: "Software\Classes\VExoPaint.Document\shell\open\command"; ValueType: string; ValueName: ""; ValueData: """{app}\bin\{#MyAppExeName}"" ""%1"""; Tasks: associatevexo

[Run]
Filename: "{app}\bin\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent
