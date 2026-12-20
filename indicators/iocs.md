# Frost indicators (build exec-20261220-210157)

Hashes are in `hashes.txt`. This file lists the other artifacts described in the README.

## Files and folders

| Path | What it is |
|---|---|
| `%LOCALAPPDATA%\Frost\` | install root (a custom root can be set in `location.txt`) |
| `%LOCALAPPDATA%\Frost\FrostSetup.exe` | stable copy of the installer |
| `%LOCALAPPDATA%\Frost\active.tag`, `build.tag` | current build tag, e.g. `exec-20261220-210157` |
| `%LOCALAPPDATA%\Frost\location.txt` | optional custom install path |
| `%LOCALAPPDATA%\Frost\.key` | DPAPI-protected secret |
| `%LOCALAPPDATA%\Frost\builds\exec-*\` | one folder per build: `Frost.exe`, `FrostInj.exe`, `Frost-Module.dll`, `decompiler.exe`, `RobloxPlayerBeta.dll`, `roblox-version.txt` |
| `%LOCALAPPDATA%\Frost\builds\exec-*\data` | junction to `%LOCALAPPDATA%\Frost\data` |
| `%LOCALAPPDATA%\Frost\data\accounts.dat` | saved Roblox accounts ("Frost account vault") |
| `%LOCALAPPDATA%\Frost\data\secrets.dat` | secrets, DPAPI-protected |
| `%LOCALAPPDATA%\Frost\data\Config\settings.json` | settings |
| `%LOCALAPPDATA%\Frost\data\ui-store.json` | UI state |
| `%LOCALAPPDATA%\Frost\data\install-id` | install id sent to the update API |
| `%LOCALAPPDATA%\Frost\data\update-log.txt` | local copy of the signed update log |
| `%LOCALAPPDATA%\Frost\data\roblox-paths.txt` | extra Roblox launcher roots |
| `%LOCALAPPDATA%\Frost\data\.defender-roots` | launcher roots added to Defender exclusions |
| `%LOCALAPPDATA%\Frost\data\Workspace\`, `AutoExecute\` | user scripts |
| `%LOCALAPPDATA%\Frost\cache\<tag>.bin` | encrypted downloaded build |
| `%TEMP%\Frost\Logs.log` | in-game module log |
| `%LOCALAPPDATA%\Roblox\Versions\version-*\RobloxPlayerBeta.dll` | replaced by Frost's DLL when the version matches `roblox-version.txt` |
| `%LOCALAPPDATA%\Roblox\Versions\version-*\RobloxPlayerBeta.dll.frost-orig` | backup of Roblox's own DLL |

Launcher folders the installer checks: `%LOCALAPPDATA%` subfolders `Roblox`, `Bloxstrap`, `Fishstrap`, `Voidstrap`, `Froststrap`, `Bubblestrap`, `Bloxstrap-Plus`, `ExploitStrap`, `Syntax`; other `%LOCALAPPDATA%` folders that contain `version-*\RobloxPlayerBeta.exe`; `%ProgramFiles%\Roblox`; paths in `roblox-paths.txt`.

## Registry

| Key / value | Data |
|---|---|
| `HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Frost` | `DisplayName` = Frost, `DisplayVersion` = 1.0.0, `Publisher` = Frost, `InstallLocation`, `DisplayIcon`, `UninstallString` = `"<root>\FrostSetup.exe" --uninstall`, `NoModify` = 1, `NoRepair` = 1 |
| `HKCU\Software\Microsoft\Windows\CurrentVersion\RunOnce\FrostCleanup` | written during uninstall: `cmd.exe /c rd /s /q "<root>" 2>nul & reg delete "HKCU\Software\Microsoft\Windows\CurrentVersion\RunOnce" /v FrostCleanup /f 2>nul` |
| `HKLM\SOFTWARE\Microsoft\Windows Defender\Exclusions\Paths` | entries for the Frost folder and Roblox launcher folders (added by PowerShell) |
| `HKLM\SOFTWARE\Microsoft\Windows Defender\Exclusions\Processes` | entries `FrostInj.exe`, `Frost.exe`, `Frost-Module.dll` |
| `HKLM\SOFTWARE\Microsoft\Cryptography\MachineGuid` | read only, used to compute the HWID |

Shortcuts: `%APPDATA%\Microsoft\Windows\Start Menu\Programs\Frost.lnk`, Desktop `Frost.lnk`, `%APPDATA%\Microsoft\Windows\Start Menu\Programs\Uninstall Frost.lnk`.

## Processes and console

| Process | Notes |
|---|---|
| `FrostSetup.exe` | installer/updater; UI title "Frost Setup" |
| `Frost.exe` | Tauri app; window/tray; also starts as `Frost.exe --mcp` |
| `FrostInj.exe` | console window title `FrostInj` |
| `decompiler.exe` | console; prints `Frost decompiler listening on ...` |
| `RobloxPlayerBeta.exe` | target process; gets `Frost-Module.dll` injected by `FrostInj.exe` |

## Named objects and mutexes

- `Local\FrostSetup_SingleInstance` (installer mutex)
- `\\.\pipe\frost-app-<...>` (app side of the IPC between `Frost.exe` and the in-game module)
- `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_<pid>` (in-game module side of the IPC; name built from the XOR-encoded format string `\\.\pipe\%s_%lu` with the Roblox PID)
- `\\.\pipe\discord-ipc-*` (Discord Rich Presence client, normal for Discord apps)
- `ROBLOX_singletonMutex` (Roblox multi-instance handle)
- Workspace folder `frost-mcp\` with a `__TOKEN__.json` drop file (MCP script channel)

## Network

| URL / host | Used by |
|---|---|
| `https://frostauth-avs.pages.dev/verify` | installer and app: `POST {}` returns build tag, payload URL, key, manifest |
| `https://api.projectfrost.live` | app updates: `/v2/release?install=<id>&have=<...>`, `/v1/blob/...` |
| `https://projectfrost.live` | download site mentioned in installer error text |
| `https://discord.gg/gffhvzQYXK` | author's Discord, in app strings |
| `https://users.roblox.com/v1/users/authenticated` | account check |
| `https://auth.roblox.com/v1/authentication-ticket` | `POST`, reads `rbx-authentication-ticket` header |
| `https://presence.roblox.com`, `https://games.roblox.com` | presence/account info |
| `https://www.roblox.com/login` | cookie capture / login |
| `https://clientsettings.roblox.com/v2/client-version/WindowsPlayer`, `https://setup.rbxcdn.com/` | Roblox version manager |
| `https://lrclib.net`, `https://api.lyrics.ovh`, `https://music.youtube.com`, `https://www.googleapis.com/youtube/v3` | music/lyrics feature |
| `https://go.microsoft.com/fwlink/p/?LinkId=2124703`, `https://aka.ms/vs/17/release/vc_redist.x64.exe` | Microsoft WebView2 / VC++ bootstrappers (legitimate, signature checked before running) |

HTTP user agent string: `Frost/3`.

## Environment variables

| Variable | Seen in | Meaning |
|---|---|---|
| `KRIOS_SKIP` | hijack DLL | hex bitmask; skips init stages |
| `KRIOS_DR` | hijack DLL | if it does not start with `of`: starts thread that clears hardware breakpoints (Dr0-Dr7) in all threads |
| `KRIOS_LUAU` | hijack DLL | if it does not start with `of`: starts the Luau state watchdog thread |
| `KRIOS_SCANTEST` | hijack DLL (stored XOR 0x5B) | value `1` starts the self-test thread |
| `FROST_HIJACK_ROOT` | installer | overrides `%LOCALAPPDATA%` for launcher discovery |
| `FROST_PROGRAM_FILES_ROOT` | installer | overrides `%ProgramFiles%` for launcher discovery |
| `FROST_APP_DIR` | `Frost.exe` | overrides the data folder |
| `FROST_DECOMPILER_THREADS`, `FROST_DECOMPILER_UPLOAD_TIMEOUT_SECS`, `FROST_DECOMPILER_QUEUE_TIMEOUT_SECS`, `FROST_DECOMPILER_QUEUE_LIMIT` | `decompiler.exe` | worker count; upload timeout default 30 s; queue timeout default 120 s; queue limit default 1024 |

## Strings

Hijack DLL (`RobloxPlayerBeta.dll`, 58,376,656 bytes):

- `KRIOS_SKIP`, `KRIOS_DR`, `KRIOS_LUAU`, `expand 32-byte k`
- `54F2B387510F3DBCADD1FF9FF6808D9E9F96F5E9E36E43AF41BDFAA0B4D35CD4`
- `DDE261C092A4E6DC0E81FC69511A53D5B5CD2A6D8F3FC895F42067ED3E646188`
- PE sections `.byfron`, `.fptable`; exports `run`, `DllEntryPoint`; resource RCDATA #101

`FrostInj.exe`:

- `FROSTWL`; `frost-pair-tok` (built from four immediates in code, not a plain string in the file)
- `[*] base 0x%llX, %d patched, %d skipped`
- `[*] hyperion base 0x%llX, %d patched, %d failed`
- `[!] nothing was patched, the target's own checks are still live`
- `[!] pairing attestation failed - module is not trusted`
- `[!] pairing: FROSTWL mismatch (module is not the one this build pairs with)`
- `[*] module file locked (run with --unlock to release)`
- patch labels: `jmp_34F00F`, `yaraScan`, `predicateJcc`, `sizeGateJb`, `moduleGateJz`, `sigcheck`, `dll_sigcheck`, ... (204 distinct)

`Frost-Module.dll` (unpacked dump):

- `Frost-Module.dll`, `%TEMP%\Frost\Logs.log`
- FROSTWL (export RVA `0x37F980`) writes `frost-pair-tok` (14 bytes, built from immediates `736F7266h`, `61702D74h`, `742D7269h`, `6B6Fh`) and returns 14; a fixed token, not a signature
- Pipe name: `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_<pid>` (format string decoded with XOR `A3` from bytes at `0x7FFB7B25FC20`)
- `1DFA5F1F06D459BADF777A4FE2AF6E0F`, `9CCB19954687582909A0198A5730188D900B9A9D47CFF51CE00D24AA9956C407` (the hex string decodes to the 32-byte marker searched in the pipe client's memory; its first 16 bytes are the AES-128 key for `BCryptGenerateSymmetricKey`; the pipe record is `BE32 length | 16-byte counter block | AES-128-CTR ciphertext`, see README section 7)
- `_fmm_q:1:`, `_fmm_q.caps`, `=_fmm_q`, `_fh_q.filter`, `passthrough NOREF`
- UI: `Scripts`, `New script`, `Execute`, `Search scripts...`, `Remote spy`, `Listening. Calls show up here as the game makes them.`, `InvokeServer`, `Decompile`, `Starting TeleportHandler...`
- Libraries: `cpp-httplib/`, `httplib::SSLClient`, mbedtls; hosts `auth.roblox.com`, `auth.roproxy.com`, `accountinformation.roproxy.com`, `api.ipify.org` and other `roproxy` mirrors
- APIs: `CreateNamedPipeA`, `ConnectNamedPipe`, `GetNamedPipeClientProcessId`, `GetExtendedTcpTable`, `VirtualQueryEx`, `ReadProcessMemory`, `BCryptOpenAlgorithmProvider`, `BCryptGenerateSymmetricKey`, `BCryptEncrypt`, `BCryptSetProperty`, `BCryptDestroyKey`

`FrostSetup.exe` bundle / `FrostSetup.dll`:

- `Local\FrostSetup_SingleInstance`, `frost-session-v1`
- `https://frostauth-avs.pages.dev/verify`
- `Add-MpPreference -ExclusionPath`, `Add-MpPreference -ExclusionProcess`
- `FrostSetup.ui.index.html`, `FrostSetup.ui.app.js`

`Frost.exe` (unpacked dump):

- `Frost account vault`, `Frost secrets`, `https://auth.roblox.com/v1/authentication-ticket`, `rbx-authentication-ticket`
- `Frost has paused attaching for now.`
- `The update isn't signed by Frost, so it wasn't downloaded.`
- `The update log's head isn't signed by Frost...`
- `Frost is a Roblox executor; these tools act on the Roblox client it's attached to.`
- `\\.\pipe\frost-app-`, `Frost/3`, `frost-cache.sqlite`, `frost-debug.log`

`decompiler.exe` (unpacked dump):

- `Frost decompiler listening on `, `Decompiling on ... threads`, `127.0.0.1:3000`, `127.0.0.1:0`
- `FROST_DECOMPILER_THREADS`, `FROST_DECOMPILER_UPLOAD_TIMEOUT_SECS`, `FROST_DECOMPILER_QUEUE_TIMEOUT_SECS`, `FROST_DECOMPILER_QUEUE_LIMIT`
- Routes `/decompile`, `/decompile/raw`, `/decompile/batch`
- Headers: `x-encode-key` (integer 0..=255), `x-decompile-style` (`quotes`: auto/double/single, `indent`: number, `newline`: lf/crlf), `x-decompile-flags`, `x-dont-reuse-var`, `x-script-name`
- Batch body `MDB1`: 4-byte magic, version 1, flags byte (only bits `0x01` and `0x08`), reserved byte 0, u32 entry count (max 50,000), then u32-length-prefixed name and code per entry; `MDB1: ` error strings; JSON batch field names `script_name`, `bytecode`, `decompilation`, `flags`
- Queue errors: `decompile queue full`, `timed out waiting for a decompile slot`, `request body upload timed out`
