# Frost executor: static analysis notes

Build analyzed: `exec-20261220-210157` (Roblox target `version-c1f9d027352b4852`)
Date: 2026-12-20
Tools: IDA Pro 9.5 (Hex-Rays, headless `idat.exe`), Python 3, capstone (raw disassembly checks), .NET bundle extraction

These are my working notes from a static analysis of the Frost Roblox executor. I looked at the files that the installer leaves in `%LOCALAPPDATA%\Frost` and at the DLL it puts into the Roblox folder. No binaries are hosted here; the decompiled code, strings and probes in this repository are the evidence behind each claim.

## Is Frost safe?

Short answer: in the code I read, Frost behaves like a Roblox executor with an account manager, not like an infostealer. That does not make it "safe" the way a normal signed app is. It is a cheat, and it weakens Windows security while it runs.

The parts that look bad are normal for an executor:

- **Windows Defender exclusions.** The installer asks for administrator rights so it can run `Add-MpPreference -ExclusionPath` for `%LOCALAPPDATA%\Frost` and the Roblox launcher folders, and add `FrostInj.exe`, `Frost.exe` and `Frost-Module.dll` to `-ExclusionProcess` (`Defender.cs`). Executors need this because antivirus products flag DLL injection and memory patching, and Defender deletes the injector or the module during install or attach. The installer's own error messages also tell users to restore files Defender quarantined and add exclusions by hand. That is not proof of malware, but it is still a trade-off: from then on, files in those folders and processes with those names are not scanned. If a future build or the update server ever went bad, Defender would not stop it.
- **It replaces a Roblox DLL.** Setup overwrites `RobloxPlayerBeta.dll` in the Roblox version folder and keeps the original as `RobloxPlayerBeta.dll.frost-orig`. The original DLL is not loaded. Frost's DLL restores the game's encrypted code from its own embedded resource instead (section 4). That is how the cheat gets around Roblox's anti-tamper.
- **The code is packed.** `Frost.exe`, `Frost-Module.dll`, `decompiler.exe` and the hijack DLL all use non-standard packers (section names like `.UPX0/.UPX1/.UPX2`, `.OHP0/.OHP1/.OHP2`, `.8Ez0/.8Ez1/.8Ez2`), and `Frost-Module.dll` has obfuscated tags such as `_fmm_q`. You have to trust the build you downloaded.
- **It updates itself from the author's servers.** Setup calls `https://frostauth-avs.pages.dev/verify`, gets a build tag, decryption key and payload, and runs what comes back. `Frost.exe` has its own update channel on `https://api.projectfrost.live`, and a remote killswitch ("Frost has paused attaching for now.").
- **It exposes Roblox scripting to AI clients.** The built-in MCP server lets an AI client run Luau, read and decompile game scripts, watch remotes, and write files in the exposed workspace.

Using it also breaks Roblox's Terms of Use and can get the account banned.

The account manager is a normal feature, not a risk in itself. Frost saves accounts the user adds into `accounts.dat` ("Frost account vault"), protected with Windows DPAPI for the current user, launches Roblox with them, and refreshes their cookies through Roblox's own `users.roblox.com` and `auth.roblox.com` endpoints. My IDA probe of the vault functions (`probe-accounts.txt`) shows only those Roblox URLs in that flow; I found no code that sends the vault or cookies to Frost's servers. It is still a file of login cookies on disk, so keep it private.

What I did *not* find: no code that reads browser passwords, Discord tokens, crypto wallets, or documents outside Frost's folders. The update signature scheme is real, even if I did not decode the algorithm. I read the decompiler server logic (HTTP surface, headers, batch parser) and the module's pairing, pipe setup and Luau hook layer, but not the Luau decompiler algorithm or every one of the 6,989 module functions. I did not run Frost, and I did not capture its traffic. A partial static review cannot prove the absence of anything.

My read: treat Frost as a game cheat with the usual cheat risks (account bans, weakened security, anonymous authors, auto-updates). If you use it, do it on an account you can afford to lose. Section 11 covers removal.

## What was reversed, and what was not

| Component | In this repo | How far I got |
|---|---|---|
| `FrostSetup.exe` | Full C# source, 15 classes (`decompiled/installer/`) | Complete. Recovered from the embedded `FrostSetup.dll` in the .NET single-file bundle. |
| `RobloxPlayerBeta.dll` (hijack) | 19 key functions plus an env-switch disassembly (`decompiled/roblox-hijack/`) | Init and unpack routines read in full. 542 functions total in IDA; the rest were not reviewed. |
| `FrostInj.exe` | 11 key functions plus the pairing disassembly (`decompiled/injector/`) | Main, patching, injection and pairing flows read. The 204 named patch patterns were counted and the patching mechanism was reviewed, not each pattern by hand. |
| `Frost.exe` | 4 probe outputs and filtered strings (`decompiled/frost-app/`) | Selected flows (accounts, IPC, decompiler start, verify, MCP tool text) traced by xrefs. The app has about 11,700 functions in IDA including Rust/Tauri library code; not all were read. |
| `decompiler.exe` | Server entry, header parsers and MDB1 batch parser pseudocode, probe listing, strings (`decompiled/decompiler/`) | Server logic read: bind address, settings, routes, request headers, MDB1 layout and limits. The Luau decompiler algorithm (ast / luau-lifter) was not reviewed. |
| `Frost-Module.dll` | Module hook functions, FROSTWL disassembly, named-pipe IPC listing, record format, decrypted constants, UI and API strings (`decompiled/frost-module/`) | Pairing export, pipe name, client check, pipe record format (big-endian length, 16-byte counter block, AES-128-CTR payload), callback dispatch, Luau `_fmm_q` hooks and UI strings read. Most of the 6,989 functions are library code and were not reviewed; the callback that receives the decrypted record was null in the dump, so its command set is still open. |

The IDA databases and full pseudocode dumps (about 825 MB) are not published here. `tools/` has the scripts that produced them, and `indicators/hashes.txt` lists the hashes of the rebuilt dumps so the excerpts can be verified.

## 1. Overview

Frost is a Roblox executor. It is made of five files plus Roblox itself:

- `FrostSetup.exe`: the installer and updater. A .NET 8 single-file bundle with a WebView2 UI.
- `Frost.exe`: the desktop app (Rust, Tauri 2). It stores settings and accounts, starts the injector and the decompiler, talks to the in-game module, and hosts an MCP server.
- `FrostInj.exe`: a small native console program that patches Roblox, injects `Frost-Module.dll`, and pairs with it.
- `Frost-Module.dll`: the DLL injected into `RobloxPlayerBeta.exe`. It draws the in-game ImGui overlay and provides the script environment.
- `decompiler.exe`: a local HTTP server that decompiles Luau bytecode to source.
- `RobloxPlayerBeta.dll` (Frost's copy): a replacement for Roblox's DLL of the same name.

Everything is installed under `%LOCALAPPDATA%\Frost`, and each downloaded build goes into its own folder under `builds\`.

## 2. Files analyzed

SHA-256 and SHA-1, build `exec-20261220-210157`:

| File | Size | SHA-256 | SHA-1 |
|---|---|---|---|
| `FrostSetup.exe` (top-level, analysed) | 72,560,656 | `07a32c3e359fb907f182d718ff91062b2f852e7d85c01064792ee4550cda71c7` | `a2d6e3d9fe5826956220b65176065476072f37ba` |
| `FrostSetup.exe` (copy in the build folder) | 72,484,294 | `eaf9667a687f951827b9024050cab8da25d971509964fed3417a6dfb498ee442` | `557533a75adec69cd6c021f449f1db4966cbdf54` |
| `Frost.exe` (packed) | 14,346,240 | `07b0981322da8c9590c65909a8cf6ee00ba2033c23b9332e536052a162a52dd2` | `40748fcd4a6a46c7d3670a0808b11bccbee18d3e` |
| `FrostInj.exe` | 145,408 | `3522140d3af55460e22c4a9573399da20fe9938b3d6929495ba395b4fb421887` | `077720bf084775e6c6131a6e7c101b855ac68548` |
| `Frost-Module.dll` (packed) | 9,106,432 | `ab8bb2779a788b16d51b047e612681714700bbf272db8aefab046f43f43554d5` | `d0acb712371b87a85bd608be6b12a16c8a3da98e` |
| `decompiler.exe` (packed) | 8,842,752 | `15c7a03162d0f74a54f64e851d89312d0e31198aaa1a156e5c17e2ee7f93d190` | `aa72f3482c98134772cc174b116c4d1c7415f5c8` |
| `RobloxPlayerBeta.dll` (hijack) | 58,376,656 | `2d521b72dd87f8196f77a0e5ddd82230930f4dd99511c12ad3c3c65fe624b7ce` | `5b2f9a3978822ac29416be2677a3449ed187da5b` |

`indicators/hashes.txt` also has SHA-256 and SHA-1 for the unpacked memory dumps, RCDATA resource #101 of the hijack DLL and the two chunks rebuilt from it (the full `0x6939000`-byte code chunk, the `0x6938CDC`-byte prefix that the hard-coded SHA-256 check covers, and the `RUNTIME_FUNCTION` table). The build also ships `roblox-version.txt` containing `version-c1f9d027352b4852`.

## 3. Installer: FrostSetup.exe

The top-level `FrostSetup.exe` is a .NET 8 single-file bundle. Extracting the bundle gives `FrostSetup.dll`, its dependencies and the UI assets. Decompiling `FrostSetup.dll` gives clean C# source; it is in `decompiled/installer/`, together with the embedded UI HTML/CSS/JS and the project file.

### Startup

`Program.cs` does the following before the UI opens:

- `--uninstall` runs `Installer.Uninstall()` and exits.
- `--heal`, `--repair`, or an executable name containing `heal`/`repair` sets repair mode. `--update` takes over the single-instance mutex.
- Single-instance mutex: `Local\FrostSetup_SingleInstance`.
- Requires Windows 10 build 17763 or newer and a 64-bit OS.
- Checks for the WebView2 runtime. If it is missing, it downloads Microsoft's bootstrapper from `https://go.microsoft.com/fwlink/p/?LinkId=2124703`, verifies the Authenticode signature belongs to "Microsoft Corporation", and runs it silently.
- Checks for the VC++ x64 runtime, and does the same with `https://aka.ms/vs/17/release/vc_redist.x64.exe`.

### Install location and layout

The root is `%LOCALAPPDATA%\Frost`. If `%LOCALAPPDATA%\Frost\location.txt` contains an absolute path, that path is used instead.

```
%LOCALAPPDATA%\Frost\
  FrostSetup.exe          stable copy of the installer
  README.txt
  active.tag              current build tag, e.g. exec-20261220-210157
  build.tag
  .key                    DPAPI-protected secret, used with SecretStore.cs
  location.txt            optional custom root
  builds\<tag>\           Frost.exe, FrostInj.exe, Frost-Module.dll,
                          decompiler.exe, RobloxPlayerBeta.dll,
                          roblox-version.txt, (FrostSetup.exe)
  builds\<tag>\data       junction to ..\..\data
  data\                   Config\settings.json, ui-store.json, install-id,
                          accounts.dat, secrets.dat, roblox-paths.txt,
                          update-log.txt, Workspace\, .defender-roots
  cache\<tag>.bin         downloaded, still-encrypted build
```

`frost-build.json` in a build folder can override the `required` file list and the `hijack` file list (`Installer.RequiredFiles` defaults to the five files listed above).

### Verify and download

`Api.cs` sends `POST {}` as JSON to `https://frostauth-avs.pages.dev/verify` (15 second timeout, 4 attempts, retry on 408/425/429/5xx). The answer has these fields:

```
{ ok, error, build_tag, payload_url, k_build,
  manifest: { files: [ { name, sha256, size } ] }, file_base }
```

There are two delivery paths:

- If `manifest.files` covers all required files and `file_base` is set, each file is fetched from `file_base + "/" + name`, checked against its SHA-256, and files already present in older builds with the same hash are reused.
- Otherwise the blob at `payload_url` is downloaded, cached as `cache\<build_tag>.bin`, and decrypted with `SessionCrypto.DecryptBlob`. The blob format is 12-byte nonce, ciphertext, 16-byte GCM tag; the 32-byte key is the base64-decoded `k_build`. The plaintext is a ZIP that is extracted into `builds\.staging-<guid>` and then moved to `builds\<build_tag>`.

`SessionCrypto.UnwrapBuildKey` also exists. It derives a key with HKDF-SHA256 from `userKey + "|" + hwid` with info `frost-session-v1` and unwraps a 16-byte-tag AES-GCM blob. The installer path I traced only calls `DecryptBlob`.

`Hwid.cs` computes `SHA-256(MachineGuid + "|" + systemDriveSerial)`: `MachineGuid` from `HKLM\SOFTWARE\Microsoft\Cryptography`, and the system drive's volume serial from `GetVolumeInformationW`.

### Windows Defender exclusions

`Defender.cs` first checks `Get-MpComputerStatus` for `RealTimeProtectionEnabled`. If Defender is active, it runs `powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -EncodedCommand <base64 UTF-16LE>` with:

```
Add-MpPreference -ExclusionPath @('<Frost folder>', '<Roblox folder>', ...) -ErrorAction SilentlyContinue
Add-MpPreference -ExclusionProcess @('FrostInj.exe','Frost.exe','Frost-Module.dll') -ErrorAction SilentlyContinue
```

It checks the result with `(Get-MpPreference).ExclusionPath`. If the non-elevated call fails, it retries up to three times with `runas` (a UAC prompt), telling the user that Defender will delete Frost's files otherwise. The excluded Roblox folders are remembered in `data\.defender-roots`.

This is normal for an executor: antivirus products flag DLL injection and memory patching, so without exclusions Defender deletes the injector or module during install or attach. It is still a trade-off. From then on, files in the Frost folder and the Roblox launcher folders, and processes named `FrostInj.exe`, `Frost.exe` or `Frost-Module.dll`, are not scanned by Defender.

### The Roblox hijack deployment

`Hijack.cs` discovers Roblox launcher roots from:

- `%LOCALAPPDATA%` subfolders named `Roblox`, `Bloxstrap`, `Fishstrap`, `Voidstrap`, `Froststrap`, `Bubblestrap`, `Bloxstrap-Plus`, `ExploitStrap`, `Syntax`;
- any other `%LOCALAPPDATA%` folder that contains `version-*\RobloxPlayerBeta.exe`;
- `%ProgramFiles%\Roblox`;
- paths listed in `data\roblox-paths.txt`;
- the testing overrides `FROST_HIJACK_ROOT` and `FROST_PROGRAM_FILES_ROOT`.

It targets only `version-*` folders whose name matches `roblox-version.txt`. For each target it kills `RobloxPlayerBeta` and `RobloxPlayerLauncher`, clears the read-only attribute and removes a deny ACE for Everyone (`icacls <dll> /remove:d *S-1-1-0`), moves the existing `RobloxPlayerBeta.dll` to `RobloxPlayerBeta.dll.frost-orig` if that backup does not exist yet, and copies Frost's DLL into place. Version folders that do not match get their backup restored.

### Watcher and uninstall

While `Frost.exe` runs, the installer keeps a watcher thread alive (`Watcher.cs`):

- every 5 seconds it re-checks the deployed DLL against the build copy and re-deploys it if it differs;
- every 500 ms it checks for new `RobloxPlayerBeta` processes and deploys into the matching version folder before the game finishes loading the DLL.

Uninstall (`--uninstall`, or the "Uninstall Frost" shortcut / Settings > Apps) restores all `.frost-orig` backups, removes the shortcuts, removes the uninstall key, deletes the DPAPI secret, clears ACLs, removes the `data` junction, and schedules removal of the install folder with `cmd /c timeout /t 2 /nobreak >nul & rd /s /q "<root>"`. It also writes a `RunOnce\FrostCleanup` value that repeats the delete on next logon.

Shortcuts created: `Start Menu\Programs\Frost.lnk`, Desktop `Frost.lnk`, `Start Menu\Programs\Uninstall Frost.lnk` (runs `FrostSetup.exe --uninstall`). Registry key: `HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Frost`.

## 4. Roblox DLL hijack: RobloxPlayerBeta.dll

This is the most interesting file. It is a 58 MB x64 DLL with sections `.byfron` (executable code), `.idata`, `.rdata`, `.data`, `.fptable`, `.rsrc` and `.reloc`. Its exports are `run` (ordinal 1, `0x180011080`, returns 1) and `DllEntryPoint` (`0x180017350`).

`DllMain` (`sub_180011010`) handles process attach by saving the module handle, calling `DisableThreadLibraryCalls`, reading the base address of `RobloxPlayerBeta.exe`, and then calling `sub_180014890` (init), `sub_180014D60` and `sub_180014C60`. On detach it calls `sub_1800134B0` and `sub_180013470`.

The init routine `sub_180014890` does, in order:

1. save its own folder and the host EXE base;
2. check process mitigation options (`sub_180011220`) and a few PE/loader checks (`sub_180011840`, `sub_180016600`, `sub_1800165D0`, `sub_1800165F0`, `sub_180016690`, `sub_180013570`);
3. call `sub_180011D00`, the resource unpacker (below);
4. `sub_180011C60` and `sub_180014350`;
5. set section characteristics to `0x60000020` (read+execute) for the sections named `.text` and `tempest` (unless skipped);
6. run later checks guarded by `sub_180014E90(2/64/4/8/16/32)`; the bit 32 stage is `RtlAddFunctionTable(BaseAddress + 0x9454000, 0x42CB1, BaseAddress)`;
7. register a table entry at `BaseAddress + 0x9973004` (`sub_1800112B0`, `sub_1800116D0`) and call `sub_180014540`.

### The unpacker, `sub_180011D00`

Roblox's `RobloxPlayerBeta.exe` ships with an encrypted `.text` section. In the Roblox build I checked (not the one Frost targets), `.text` at RVA `0x1000` has virtual size `0x6938B8C`, characteristics `0x20` on disk (code, not readable or executable), and about 8.0 bits/byte entropy. Frost's DLL carries its own copy of the decrypted code. The copy lives in RCDATA resource #101 (`FindResourceW(hModule, 101, 10)`, 58,164,183 bytes; SHA-256 `64a4bd4554b088ea1f57ed70fd9397c3abbb120941423b86f865436bab2d4f78`, SHA-1 `b90472ec0ad46b449837da66694680262e23f58e`).

The resource layout after decryption:

| Offset | Size | Meaning |
|---|---|---|
| 0x00 | 12 | ChaCha20 nonce |
| 0x0C | 52 | ChaCha20-encrypted header (magic `0x3253524B`, bytes `KRS2`, version 1, flags, sizes) |
| 0x40 | `comp1` | encrypted/compressed copy of the game `.text` |
| 0x40 + `comp1` | `comp2` | encrypted/compressed unwind data |

The 52 header bytes at offset 12 are decrypted with the same ChaCha20 keystream (`sub_1800126F0`, constant `"expand 32-byte k"`). The 32-byte key is assembled at runtime from two constants in `.rdata` that are XORed together. The header fields are checked against fixed values:

- magic `844321355` (`0x3253524B`), version 1, trailing field 0, flags must be 0 or 1;
- first chunk size `110333952` (`0x6939000`), second chunk size `3283020` (`0x32184C`), unwind entry count `273585` (`0x42CB1`);
- `comp1 + comp2 + 64` must equal the resource size; in this build `flags` is 1 (both chunks compressed), `comp1 = 56385047`, `comp2 = 1779072`, and the sum is `58164183`.

If flags is 1, both chunks are compressed. Each chunk is decrypted in a temporary buffer with the same keystream (the keystream offset continues from the header) and decompressed with `RtlDecompressBufferEx(4, ...)` (XPRESS Huffman) using `RtlGetCompressionWorkSpaceSize(4, ...)`. If flags is 0, the decrypted bytes are written straight to the destination.

Destinations, relative to `RobloxPlayerBeta.exe`'s base:

- `+0x1000`, size `0x6939000`: the game `.text`;
- `+0x9454000`, size `0x32184C`: the `RUNTIME_FUNCTION` table (inside the zero-filled part of `.data`).

After each write the code checks SHA-256 (`sub_1800118F0`) against two hard-coded hex strings:

```
54F2B387510F3DBCADD1FF9FF6808D9E9F96F5E9E36E43AF41BDFAA0B4D35CD4  (over the first 0x6938CDC bytes)
DDE261C092A4E6DC0E81FC69511A53D5B5CD2A6D8F3FC895F42067ED3E646188  (second chunk)
```

The hard-coded `54F2B387...` check covers only the first `0x6938CDC` bytes of the `0x6939000`-byte code chunk, not the whole chunk. The full restored chunks have SHA-256 `0171b7ae...` (code) and `dde261c0...` (unwind table), with SHA-1 `7f0c469e...` and `f07832a8...`. I rebuilt both chunks with ChaCha20 and `RtlDecompressBufferEx`; the hard-coded checks match, and the full code-chunk hash and all SHA-1 values are in `indicators/hashes.txt`.

Then it flushes the instruction cache, makes the restored code read+execute, makes the unwind table read-only, raises the process working set (`SetProcessWorkingSetSizeEx` to at least `0xAC5AB70`), `VirtualLock`s the code region, and uses `PrefetchVirtualMemory` / `DiscardVirtualMemory` while it works. The unwind table is registered with `RtlAddFunctionTable` later in init.

In plain terms: the real `RobloxPlayerBeta.dll` from Roblox is not loaded, and its job of restoring the game's protected code is done by Frost's DLL using Frost's own pre-built copy. What else the original DLL would have done (integrity checks, anti-tamper) does not happen.

### Environment variables and anti-debug pieces

`sub_180014E90(bit)` reads `KRIOS_SKIP`, parses it as a hexadecimal bitmask (once per thread, cached in TLS), and returns true when a bit is set. The init routine uses the bits to skip stages (1 = section permissions, 2/64/4/8/16/32 = later checks and the function-table registration, 128 = an early check). It looks like a debugging aid left in the build. Note that the first init check is inverted: if `KRIOS_SKIP` bit `0x80` is not set, the code requires `sub_180014350()` to succeed. None of the `KRIOS_*` names exist as plain strings in the DLL: the IDA listing (`env_switch_disassembly.txt`) shows `sub_180014E90` building `KRIOS_SKIP` from three immediates (`4F49524Bh`, `4B535F53h`, `5049h`).

Other switches:

- `KRIOS_DR`: unless the value starts with `of`, `sub_1800157A0` starts a low-priority thread (`sub_180015510`) that walks the process's threads with `NtGetNextThread`, suspends each, and clears hardware breakpoint registers Dr0-Dr7 through `GetThreadContext`/`SetThreadContext`. This breaks hardware-breakpoint debugging of the Roblox process. If set to start with "of" (e.g. `off`), the thread is not started.
- `KRIOS_LUAU`: same pattern. Unless the value starts with `of`, `sub_180015430` starts `sub_180015210`, a thread that sleeps 3 seconds and then walks Luau state structures at fixed offsets inside the Roblox EXE (`BaseAddress + 0x8E16368` as the first pointer) every few seconds. I did not fully decode what it does with them; it is part of keeping the Luau runtime consistent for the executor.
- `KRIOS_SCANTEST`: stored XOR-encoded (`0x5B`) in `.rdata`; when the value is `1`, `sub_180013260` starts the thread at `StartAddress` (`sub_180013310`). I did not analyse that thread in detail.
- `sub_180016010`/`sub_180016410`: a low-priority loop (sleep 250 ms) that scans memory regions and updates a global state. I did not identify its exact purpose.

`sub_180011090` calls `SetProcessValidCallTargets` to add valid call targets for a CFG-protected region, and `sub_180011220` queries `GetProcessMitigationPolicy(..., 7, ...)` (child process / dynamic code policy).

## 5. Injector: FrostInj.exe

A 145 KB x64 MSVC console program, not packed, with 1,177 functions and about 650 strings. Icon/console title is `FrostInj`.

Command line handling in `sub_140013160`:

- `--unlock`: release the file lock on `Frost-Module.dll` and exit;
- `--inject-only`: skip the patching stage;
- `--pid N` or a positional number: attach to that PID; otherwise it finds `RobloxPlayerBeta.exe` through a toolhelp snapshot and requires the process token to be elevated if needed.

The normal sequence, when not `--inject-only`:

1. Open the target (`OpenProcess` with `0x47A` access).
2. Find the main module base and the `RobloxPlayerBeta.dll` base in the target. The log calls the DLL "hyperion".
3. Suspend all target threads (`Thread32First`/`Thread32Next`, `SuspendThread`).
4. For every patch entry, read the bytes at the site (`ReadProcessMemory`) and compare them with the expected old bytes (`sub_1400135C0`) or with the already-patched bytes. Only a matching site is patched: `VirtualProtectEx(RWX)`, `WriteProcessMemory`, restore protection (`sub_140013AD0`). Mismatches are skipped with `[!] %s @ 0x%llX: signature mismatch, skipped`.
5. Log `[*] base 0x%llX, %d patched, %d skipped` for the EXE and `[*] hyperion base 0x%llX, %d patched, %d failed` for the DLL, or warn `[!] nothing was patched, the target's own checks are still live`.
6. Resume the threads.

The patch table is version-specific: 204 distinct labels in the strings, named after what they patch (`jmp_34F00F`, `jcc_*`, `nop*`, `yaraScan`, `predicateJcc`, `sizeGateJb`, `moduleGateJz`, `sigcheck`, `dll_sigcheck`, and so on). Addresses in the names are RVAs in the 0x6939000-byte `.text`. I did not annotate all 204 sites; the mechanism is clear (disable anti-tamper/anti-cheat checks so the injected module can load), the individual checks are version-bound.

Injection (`sub_1400114C0`):

1. Resolve `LoadLibraryW` in the target and allocate memory there.
2. Write the UTF-16 path to the module (`Frost-Module.dll` next to the injector) and a small stub.
3. Find a usable thread-pool queue object in the target and queue the stub to it rather than calling `CreateRemoteThread` directly (`no usable thread pool queue in target` if it fails).
4. Poll the module list for up to 15 seconds until `Frost-Module.dll` appears.

Pairing (`sub_140014580`): resolve the export `FROSTWL` in the loaded module, allocate a 14-byte output buffer in the target, run a remote thread (`sub_1400143D0` builds the stub) that calls `FROSTWL(buffer)`, and check the result. On success the buffer must equal `frost-pair-tok`, and the log prints `[*] pairing: FROSTWL ok`. The token is not a plain string in the file: the IDA listing (`pairing_disassembly.txt`) shows four `mov` immediates that build it on the stack (`736F7266h`, `61702D74h`, `742D7269h`, `6B6Fh`). Errors: `[!] pairing attestation failed - module is not trusted`, `[!] pairing: FROSTWL mismatch (module is not the one this build pairs with)`, `[!] pairing: FROSTWL export not found in module`.

After a successful injection the injector keeps `Frost-Module.dll` open with a lock on the file (`[*] module file locked (run with --unlock to release)`). Other strings show the usual diagnostics: `[!] OpenProcess failed (%lu), run as admin`, `[!] injection failed`, `[!] target is not elevated (run as admin)?`, and version checks of the Roblox executable.

## 6. Frost.exe (Tauri app)

A 14 MB Rust/Tauri 2 executable, packed (`.UPX0/.UPX1/.UPX2`, raw size 0 on disk). I dumped it from memory after the loader finished and rebuilt a PE for IDA. The IDA database has 11,747 functions including statically linked Rust and Tauri code; I read the security-relevant flows by xrefs. The main strings say `src-tauri\src\mcp.rs`, `mcp_more.rs`, `update.rs`, `web.rs`, `win.rs`, `host.rs`, `console.rs`.

Data directory: `%LOCALAPPDATA%\Frost\data` by default, overridable with `FROST_APP_DIR` or the `location.txt` mechanism. Files seen in strings and in the live install:

- `accounts.dat` (saved Roblox accounts, "Frost account vault")
- `secrets.dat` ("Frost secrets", DPAPI-protected)
- `Config\settings.json`, `ui-store.json`, `install-id`, `roblox-paths.txt`, `update-log.txt`, `frost-cache.sqlite`, `frost-debug.log`
- `Workspace\` (scripts, files) and `AutoExecute\` (`AutoExecute/x.lua` is executed when a game loads if that option is on)
- `pending.txt` (pending update staging)

The observed `settings.json` keys give a good idea of the feature set: `antiAfk`, `autoAttach`, `autoCookieRefresh`, `autoExecPrimary`, `autoUpdate`, `betaUpdates`, `blockKeySystem`, `blurNames`, `capturePrivacy`, `closeToTray`, `consoleRedirect`, `crashReports`, `dc` (decompiler style/flags), `discordRpc`, `fpsCap`, `hotkey`, `hubConfirm`, `hwAccel`, `inGameUi`, `multiInstance`, `perGameAx`, `purchasePrompts`, `rakNet`, `runOnInject`, `sourceHaxHell`, `sourceRobloxScripts`, `sourceRscripts`, `sourceScriptBlox`, `splash`, `startup`, `topMost`, `versionPin`, `warnObfuscated`, `warnUnverified`, `window`.

### Saved accounts

`Frost account vault` is the string block at `0x140BB6BF8`. The related function (`sub_140110E6A`) opens the vault; `sub_1401110DF` requests a fresh authentication ticket with `POST https://auth.roblox.com/v1/authentication-ticket` and reads the `rbx-authentication-ticket` response header. A 401 gives the message "This account's cookie has expired. Add the account again with a fresh cookie." A second URL, `https://users.roblox.com/v1/users/authenticated`, validates the cookie. The accounts are saved after a normal Roblox login (`https://www.roblox.com/login`, cookie `.ROBLOSECURITY`). This is how the launcher can start Roblox under a chosen saved account.

This is the account manager feature: it stores the user's own accounts and uses them to launch Roblox. The IDA probe (`probe-accounts.txt`) decompiles the vault functions (`sub_140110E6A`, `sub_140111345`, `sub_140111077`, `sub_140116C20`); the only hosts in that flow are Roblox's. I saw no code that uploads `accounts.dat` to Frost's servers. The file is DPAPI-encrypted for the current Windows user; treat it as private login data.

### Attach, inject, and IPC

The app locates Roblox (or launches it with a chosen account and optional game/place), starts `FrostInj.exe` next to `Frost.exe`, and checks errors such as `FrostInj.exe is missing next to Frost.exe`, `injector exited with code`, `The injector took too long.` Selected strings show an auto-attach option, multi-instance support (`ROBLOX_singletonMutex`), and hotkeys.

It starts `decompiler.exe` as a local child process and talks to it over `http://127.0.0.1:<port>`. The in-game module is reached through a named pipe with the prefix `\\.\pipe\frost-app-` (`0x140685F81`). The MCP server also uses a Luau drop file: scripts write `frost-mcp/__TOKEN__.json` in the game Workspace and the module answers with `__HS:JSONEncode` when the executor polls it (the exact token protocol is visible in the MCP strings, e.g. "Wait a little longer: the script is still running").

`Frost.exe` also uses the Discord IPC pipe `\\.\pipe\discord-ipc-*` for Rich Presence, and `Frost/3` as its HTTP user agent.

### MCP server

`Frost.exe --mcp` runs a stdio MCP server named `frost-mcp`. Setup adds it to AI clients automatically: `claude mcp add --scope user frost -- ...`, plus edits to `mcp.json`, `claude_desktop_config.json`, `.claude.json`, Cursor (`.cursor`), Codeium/Windsurf, and Gemini settings. The tool descriptions are one big block at `0x1406851A8`; the full list is in `decompiled/frost-app/mcp-tools-strings.txt`. Names I saw: `list_clients`, `set_active_client`, `attach`, `launch_roblox`, `restart_roblox`, `list_accounts`, `execute_script`, `remote_spy` (`list_remotes`, `get_connections`), `get_game_notes`, `save_game_note`, `get_children`, `find_instances`, `get_instance`, `list_game_scripts`, `search_scripts`, `decompile_script`, `get_script_env`, `list_game_scripts`, `list_servers`, `list_files`, `get_output`, `executor_logs`, `list_scripts`, plus read/write file tools, screen capture, saveinstance and teleport tools mentioned in the tool text. The intro string is explicit about the purpose: "Frost is a Roblox executor; these tools act on the Roblox client it's attached to."

### Updates and killswitch

`Frost.exe` updates itself through `https://api.projectfrost.live`:

- `GET /v2/release?install=<install-id>&have=<...>` (plus `betaUpdates`), response fields `available`, `manifest`, `files`, `sha256`, `chunks`, `notes`, `mandatory`, `ready`;
- chunks from `/v1/blob/...`;
- a local `update-log.txt` that acts as a public update log. The messages show the checks: "The update isn't signed by Frost, so it wasn't downloaded.", "The update log's head isn't signed by Frost...", "This update isn't in Frost's public update log...", "Frost's update log doesn't match what this PC saw before...". The local file in the analyzed install was `85 54116be6751d89de47e42bd66599d1d07596a0d337eb29e35e693c07c9717fb5`. I did not decode the signature algorithm.
- Updates that cannot replace a file in use are applied on the next start or attach (`pending.txt`, `--wait`).

`update.rs` also handles a killswitch: `Frost has paused attaching for now.` Nothing else in the app attaches Roblox when that flag is on.

### Tauri command allowlist

The allowlist string at `0x140BA90C0` lists command pairs (`allow-<name>` + `<name>`). They cover accounts (`account_add_cookie`, `account_browser`, `account_launch`, `account_presence`, `account_prune`, `account_saved`, `account_sign_in`), settings (`settings_get`, `settings_set`, `store_load`, `store_save`, `secret_get`, `secret_set`, `set_data_folder`, `set_fps_cap`, `set_hotkey`, `set_zoom`, `set_redirect_console`), files (`workspace_files`, `workspace_read`, `workspace_write`, `save_text`, `open_folder`, `pick_file`, `pick_folder`), MCP (`mcp_info`, `mcp_remove`, `mcp_set_tool`, `mcp_setup`, `mcp_status`, `mcp_test`), Roblox versions, updates, themes, music/lyrics, `execute`, `kill`, `defender_exclude`, `autoexec_sync`, `ingame_theme`, `presence_music`, `hub_fetch`, `find_roblox`, `user_lookup`, `uninstall`, and window controls. The block is in `decompiled/frost-app/strings-interesting.txt`.

### Other pieces

- Music/lyrics integration: `lrclib.net`, `api.lyrics.ovh`, `music.youtube.com`, `googleapis.com/youtube/v3` (the strings `music_lyrics`, `music_search`, `music_radio`). Nothing malicious there, just an extra feature.
- Roblox version download: the app fetches Roblox versions from `clientsettings.roblox.com/v2/client-version/WindowsPlayer` and `setup.rbxcdn.com` (its Versions page lets the user pin or install the version a given Frost build supports).
- Discord: `https://discord.gg/gffhvzQYXK` (author's support server), Rich Presence over the Discord IPC pipe.
- UI window class `-Local\{570e7899-8d43-4021-8bf7-315e5295a617}-` (Tauri/WebView2 host window class seen in the string table).

## 7. In-game module: Frost-Module.dll

A 9.1 MB x64 C++ DLL (MSVC runtime strings such as `std::bad_alloc`), packed (`.OHP0/.OHP1/.OHP2`; the memory dump shows a 0x15A3000 image). The packed DLL has one export: `FROSTWL` (ordinal 1, RVA `0x37F980`). IDA counts 6,989 functions and 25,154 strings in the unpacked dump. Most of them are Luau, ImGui, cpp-httplib and mbedtls library code.

I read the pairing export, the Luau hook strings and functions, the named-pipe setup and the API resolution by hand. The rest of the 6,989 functions were not read one by one. Files: `decompiled/frost-module/`.

### Pairing export FROSTWL

The function at `0x7FFB7AE6F980` (RVA `0x37F980`) is 46 bytes (`frostwl_disassembly.txt`):

- if `rcx == 0` or `edx < 14`, it returns 0;
- it writes the 14 bytes `frost-pair-tok` from four immediates (`0x736F7266`, `0x61702D74`, `0x742D7269`, `0x6B6F`) to `[rcx]` and returns 14.

So the "attestation" in `FrostInj.exe` is a fixed 14-byte string check. The module does not compute a challenge, a signature or a per-build value. Any DLL with the same export name and the same hard-coded string would pass it. It shows that the injector and the module come from the same code base, not that the module is authentic.

### Named-pipe IPC (`ipc_pipe_disassembly.txt`, `decrypted-constants.txt`, `record_format.txt`)

The routine at `0x7FFB7AF7C0F0` is the IPC entry point. It resolves its Win32 APIs at run time (through lazy resolver calls and `GetProcAddress`-style helpers): `CreateNamedPipeA`, `ConnectNamedPipe`, `GetNamedPipeClientProcessId`, `OpenProcess`, `VirtualQueryEx`, `ReadProcessMemory`, and the `bcrypt.dll` functions. Then it does this:

1. It decodes a 15-byte rdata block at `0x7FFB7B25FC20` with XOR `0xA3` and gets the format string `\\.\pipe\%s_%lu`.
2. It formats the pipe name with `%s` = the plain string `1DFA5F1F06D459BADF777A4FE2AF6E0F` and `%lu` = `GetCurrentProcessId()`. The pipe is `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_<pid>`. That is the server side that `Frost.exe` connects to. (The app-side pipe prefix `\\.\pipe\frost-app-` is a different pipe.)
3. It calls `CreateNamedPipeA` on that name with a first-instance flag, then waits for a client (`ConnectNamedPipe` at `0x7FFB7AF7C3EC`).
4. After a client connects, it gets the client PID (`GetNamedPipeClientProcessId`), compares it with its own PID, and opens the client process. It scans the client's memory (`VirtualQueryEx` + `ReadProcessMemory`) for a 32-byte pattern. The pattern is decoded from the ASCII hex string at `0x7FFB7B25FA00`:
   `9CCB19954687582909A0198A5730188D900B9A9D47CFF51CE00D24AA9956C407`.
   If the pattern is not found, the routine stops. This binds the pipe to a peer process that holds the same constant (`Frost.exe`).
5. It reads a record from the pipe. All three reads go through obfuscated call thunks that resolve to `KERNEL32!ReadFile` (checked with `tools/thunk_trace.py` and the dump's module list). The record layout is:

| Offset | Size | Field |
|---|---|---|
| 0 | 4 | `length`, big-endian on the wire: the raw dword goes through `htonl` (thunk to `WS2_32!htonl`), and the result must be `1..0x4000000` (64 MiB) |
| 4 | 16 | 16-byte counter block |
| 20 | `length` | ciphertext (the plaintext has the same length) |

6. It sets up BCrypt: `BCryptOpenAlgorithmProvider` with `AES`, sets `ChainingMode` to `ChainingModeECB` (one block at a time), and calls `BCryptGenerateSymmetricKey` with `cbSecret = 0x10` at `0x7FFB7AF7D14C`. The 16-byte key is the first half of the decoded 32-byte marker:
   `9c cb 19 95 46 87 58 29 09 a0 19 8a 57 30 18 8d`.
   The last 16 bytes of the marker are used only for the client memory scan.
7. It decrypts the ciphertext in a loop at `0x7FFB7AF7D17E-0x7FFB7AF7D352`. The 16-byte record block at offset 4 is the initial counter block: bytes 0..11 stay as the nonce, and bytes 12..15 are overwritten with a big-endian 32-bit block counter that starts at 0. For each block it calls `BCryptEncrypt` on that 16-byte block (16 bytes in, no IV, ECB) to get 16 bytes of keystream and XORs `min(16, remaining)` bytes of it into the ciphertext buffer. The counter is incremented; the last 4 bytes of the 16-byte block on the wire are ignored. This is AES-128-CTR with a 96-bit nonce, no padding and no MAC.
8. When the whole record is decrypted, it copies the plaintext bytes into a `std::string` (constructor at `0x7FFB7ABFE2D0`), locks a global `std::mutex` at `0x7FFB7B38D600`, takes a callable object from the global pointer at `0x7FFB7B38D688`, unlocks the mutex, and, if the object is not null, calls its virtual method at vtable offset `0x10` with the `std::string` as argument (`0x7FFB7AF7D501-0x7FFB7AF7D50C`). It destroys the callable and the string, then goes back to `CreateNamedPipeA` for the next client.
   - The lock is the routine at `0x7FFB7ADB3AE0` and the unlock is the thunk at `0x7FFB7B47F76C`. They call helper targets `0x7FFB882E7D50` and `0x7FFB882E7E90`; the same pair is used around a second mutex at `0x7FFB7B38D690` (`0x7FFB7AF7CB05` locks, `0x7FFB7AF7CD10` unlocks). Both targets are outside the dumped image and were not in the module list of the helper process, so I cannot name the CRT functions. The lock wrapper has the MSVC `std::mutex::lock` shape (return-code checks, the `0x7fffffff`/`0x7ffffffe` owner sentinel, `_Throw_Cpp_error` codes 5 and 6).
   - The callable object at `0x7FFB7B38D688` is a `std::function`-style wrapper (64 bytes, manager pointer at +0x38, vtable slots 0, 8, `0x10` and `0x20` for move/copy/invoke/destroy). The pointer was zero in the dump, so the code that installs it and the set of commands are not identified.

In short: the module acts as a named-pipe server on a constant-derived name with the Roblox PID, checks that the client process contains a hard-coded 32-byte marker, and then accepts records of the form `BE32 length | 16-byte counter block | AES-128-CTR ciphertext`. The 16-byte AES key is hard-coded (first half of the marker); the record itself carries the 12-byte nonce prefix. That key is in the module and in the app, so it is obfuscation of the local IPC channel, not a secret. The command set is open: the callback slot is empty in the dump, and I did not read the client side in `Frost.exe`.

### Luau hooks (`module_decompiled.c`)

- **`_fmm_q`.** The function `sub_7FFB7AE69F80` compiles the Luau source `local function call(f, ...) return f(...) end return call` and stores the result under the debug name `=_fmm_q`. Other code reads and writes `_fmm_q.caps`, looks for the chunk prefix `_fmm_q:1: `, and uses the strings `_fh_q.filter`, `passthrough NOREF`, `NOREF`, `missing`. In `sub_7FFB7B00E4D0` a call site checks the `_fmm_q` marker and sends the call through the `caps` table. This is the hook layer for the executor's function environment, not Roblox's own code. The exact capability checks were not traced.
- **Executor environment.** Strings such as `getgenv`, `getrenv`, `loadstring`, `spawn`, `delay`, `getfenv`/`setfenv`, `cloneref`, `push_idle_hook@antiafk` are in the module. It provides the usual executor globals and an anti-AFK hook.
- **Network.** `GetExtendedTcpTable` from `iphlpapi.dll` is resolved at run time (`sub_7FFB7AF7AB00`) to enumerate TCP connections (used for Roblox server/connection info). The module also embeds the `cpp-httplib` HTTP client (`cpp-httplib/`, `httplib::SSLClient`) with mbedtls (TLS 1.2/1.3, AES-GCM, ChaCha20). There is no WinHTTP. Roblox API hosts (`auth.roblox.com`, `auth.roproxy.com`, `accountinformation.roproxy.com`), `api.ipify.org` and other `roproxy` mirrors appear in its strings, as do many Roblox FFlags and Luau flags. I did not trace which code calls the HTTP client or the Roblox hosts. I found no string in the module that points at a Frost-owned server.
- **Logging.** `%TEMP%\Frost\Logs.log`, format strings `log[%s] %s\n[%s] %s: %s` and `%sLogs.log`.
- **Remote spy / UI.** The overlay string block at `0x7FFB7B25D000` (`strings-overlay-ui.txt`) is the ImGui overlay: "Scripts", "New script", "Execute", "Search scripts...", "Scripts in this game", "Remote spy", "Listening. Calls show up here as the game makes them.", "InvokeServer", "Decompile", "Save instance", "Console", "Performance", "Settings", plus the executor UI. The `remote_spy` strings belong to this layer. Teleport helper strings `Starting TeleportHandler...` and `TpHandler` are also present.
- **Runtime API names** (`strings-runtime-api.txt`): `CreateNamedPipeA`, `ConnectNamedPipe`, `GetNamedPipeClientProcessId`, `CreateToolhelp32Snapshot`, `Process32FirstW`/`Process32NextW`, `GetExtendedTcpTable`, `VirtualQueryEx`, `OpenProcess`, `ReadProcessMemory`, `BCryptOpenAlgorithmProvider`, `BCryptGenerateSymmetricKey`, `BCryptEncrypt`, `BCryptSetProperty`, `BCryptDestroyKey`, `RtlVirtualUnwind`, `ExitThread`. These names do have direct references in the code, through RIP-relative pointers and lazy resolvers (`scan_module_refs.txt`). The code also uses an XOR-obfuscated 15-byte format string and hex constants, as listed above.

## 8. Decompiler server: decompiler.exe

An 8.8 MB Rust x64 console program, packed (`.8Ez0/.8Ez1/.8Ez2`). The unpacked dump has 21,956 functions and 7,901 strings. The binary contains axum, tokio, hyper, rayon and tracing (Rust); module paths in strings are `ast\src\...` and `luau-lifter\src\...`. I read the server entry, the request header parsers and the batch body parser in IDA (`decompiler_server.c`), plus the probe listing `probe-server.txt`.

### Listen address and settings

- The server binds `127.0.0.1:3000` by default (`sub_7FF6D7EAB286`). The strings also contain `127.0.0.1:0` (an ephemeral port); the app reads the actual port from the startup line `Frost decompiler listening on ...`. It also prints `Decompiling on ... threads`.
- Environment variables, read at startup:
  - `FROST_DECOMPILER_THREADS` (worker count)
  - `FROST_DECOMPILER_UPLOAD_TIMEOUT_SECS` (default 30)
  - `FROST_DECOMPILER_QUEUE_TIMEOUT_SECS` (default 120)
  - `FROST_DECOMPILER_QUEUE_LIMIT` (default 1024)
- Queue error strings: `decompile queue full`, `timed out waiting for a decompile slot`, `request body upload timed out`.
- The parsed handlers have no authentication, no TLS and no host check. I found no outbound URL in the binary; the only addresses in the server code are the loopback bind strings. Any local process that can connect to the port can send jobs.

### Endpoints and headers

Routes: `/decompile`, `/decompile/raw`, `/decompile/batch` (registered in the main function `sub_7FF6D7EA71A0`; the `batch` probe shows the router table with `/decompile/raw` and `/decompile/batch`).

Request headers parsed per request:

- `x-encode-key`: must be an integer in 0..=255 (error string `x-encode-key must be an integer 0..=255`). It is the endecode/obfuscation byte for the Luau bytecode.
- `x-decompile-style`: JSON object. Fields seen: `quotes` (`auto`, `double`, `single`), `indent` (number), `newline` (`lf`, `crlf`). Errors: `style 'quotes' must be auto, double or single`, `style 'indent' must be a number`, `style 'newline' must be lf or crlf`, `x-decompile-style must be valid UTF-8`.
- `x-decompile-flags`: flag string (must be valid UTF-8; error `x-decompile-flags must be valid UTF-8`).
- `x-dont-reuse-var`: option string (must be valid UTF-8).
- `x-script-name`: name used in the script output/diagnostics.

### Batch body: JSON or MDB1

`/decompile/batch` takes either JSON (`Content-Type: application/json`) or a binary body in the custom `MDB1` format. The parser (`sub_7FF6D7E9B4F0`) and its error helpers are in `decompiler_server.c`.

MDB1 layout read from the parser:

| Offset | Size | Field |
|---|---|---|
| 0 | 4 | magic `MDB1` (`0x3142444D` little-endian) |
| 4 | 1 | version, must be 1 |
| 5 | 1 | a byte the parser loads; I did not see a check on it (send 0) |
| 6 | 1 | flags; only bits `0x01` and `0x08` are accepted, other bits are rejected (`flags & 0xF6`) |
| 7 | 1 | reserved, must be 0 |
| 8 | 4 | entry count, u32, maximum 50,000 (`0xC350`) |

Then, per entry: u32 name length + name bytes, u32 code length + code bytes (each with bounds checks). Error strings: `MDB1: truncated header`, `MDB1: truncated (name)`, `MDB1: truncated (code)`, `MDB1: truncated (name length)`, `MDB1: truncated (code length)`, `MDB1: bad magic (expected an MDB1 batch body; send Content-Type: application/json for a JSON batch)`, `MDB1: unsupported version`, `MDB1: unsupported flags byte 0x...`, `MDB1: reserved byte must be zero in v1`, `MDB1: too many entries`, `MDB1: code too large`, `MDB1: name too large`.

JSON path: `JsonBatchRequest` and `JsonBatchItem` serde structs (field-name strings `script_name`, `bytecode`, `decompilation`, `flags`). I did not reconstruct the full JSON shape.

The Luau-to-source decompiler itself (the ast and luau-lifter crates) was not reviewed. What can be said: it is a large custom Luau decompiler, it runs locally, and the HTTP layer has no authentication.

## 9. Indicators

Quick list; full details, including registry values and strings, are in `indicators/iocs.md`.

Files and paths:

- `%LOCALAPPDATA%\Frost\` (or custom root from `%LOCALAPPDATA%\Frost\location.txt`)
- `%LOCALAPPDATA%\Frost\builds\exec-*\Frost.exe`, `FrostInj.exe`, `Frost-Module.dll`, `decompiler.exe`, `RobloxPlayerBeta.dll`, `roblox-version.txt`
- `%LOCALAPPDATA%\Frost\data\accounts.dat`, `secrets.dat`, `Config\settings.json`, `install-id`, `update-log.txt`, `roblox-paths.txt`, `.defender-roots`
- `%TEMP%\Frost\Logs.log`
- In a Roblox `version-*` folder: `RobloxPlayerBeta.dll.frost-orig` next to a replaced `RobloxPlayerBeta.dll`

Registry:

- `HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Frost`
- `HKCU\Software\Microsoft\Windows\CurrentVersion\RunOnce\FrostCleanup` (only after uninstall)
- Windows Defender exclusions under `HKLM\SOFTWARE\Microsoft\Windows Defender\Exclusions\Paths` and `...\Exclusions\Processes` (added by script)

Processes: `Frost.exe`, `FrostSetup.exe`, `FrostInj.exe`, `decompiler.exe`.

Named objects: `Local\FrostSetup_SingleInstance`, `\\.\pipe\frost-app-*` (app side), `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_<pid>` (in-game module side; the name is built from an XOR-obfuscated format string and the Roblox PID).

Domains and URLs:

- `https://frostauth-avs.pages.dev/verify`
- `https://api.projectfrost.live` (`/v2/release`, `/v1/blob/...`)
- `https://projectfrost.live` (download page, from error text)
- `https://discord.gg/gffhvzQYXK`

Environment variables used by the files: `KRIOS_SKIP`, `KRIOS_DR`, `KRIOS_LUAU`, `KRIOS_SCANTEST` (hijack), `FROST_HIJACK_ROOT`, `FROST_PROGRAM_FILES_ROOT` (installer test overrides), `FROST_APP_DIR`, `FROST_DECOMPILER_*` (decompiler).

Strings worth grepping for: `frost-pair-tok`, `FROSTWL`, `[*] hyperion base 0x%llX`, `Frost account vault`, `Frost decompiler listening on`, `Frost has paused attaching for now.`, `Frost/3`, `frost-session-v1`, `1DFA5F1F06D459BADF777A4FE2AF6E0F`, `9CCB19954687582909A0198A5730188D900B9A9D47CFF51CE00D24AA9956C407`, `_fmm_q`, `MDB1`.

## 10. Detection

For the shipped files, hash matching with `indicators/hashes.txt` is the reliable check. Three of the executables are packed, so plain strings only show up in memory or in unpacked dumps. Some strings do not exist in the files at all: IDA shows that `KRIOS_SKIP` and `frost-pair-tok` are built from immediates in code, and the module's pipe format string is XOR-encoded, so a file string scan will miss them.

Behavioral checks that do not depend on hashes:

- A Roblox `version-*` folder that contains `RobloxPlayerBeta.dll.frost-orig`.
- `RobloxPlayerBeta.exe` with a loaded module named `RobloxPlayerBeta.dll` that does not match the Roblox-signed original (compare it with the `.frost-orig` backup, or check the file hash against Roblox's).
- A process named `FrostInj.exe` opening `RobloxPlayerBeta.exe` with write access while suspending its threads.
- `decompiler.exe` listening on `127.0.0.1:3000`.
- A named pipe `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_<pid>` created by `RobloxPlayerBeta.exe` (the module's IPC server), or a `%TEMP%\Frost\Logs.log` file.
- Event ID 5007 / PowerShell script-block logs for `Add-MpPreference -ExclusionPath` and `-ExclusionProcess FrostInj.exe/Frost.exe/Frost-Module.dll`, or Defender exclusions that point at `%LOCALAPPDATA%\Frost` or a Roblox folder.
- The mutex `Local\FrostSetup_SingleInstance`, the pipe `\\.\pipe\frost-app-*`, or a pipe `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_*`.

Keep false positives in mind: the words `Frost`, `FROSTWL` or `RobloxPlayerBeta.dll` also occur in harmless files, and domains like Discord or YouTube are normal app traffic. Use the pairs from `indicators/iocs.md`, not single generic words.

## 11. Removing Frost

If Frost is installed and you want it gone:

1. Run `FrostSetup.exe --uninstall` (or Start Menu > Uninstall Frost). If Frost is already deleted, restore it from quarantine or download the same build. The uninstaller restores `RobloxPlayerBeta.dll` from `.frost-orig`, removes shortcuts, the registry key and the secret, and schedules folder removal with `RunOnce\FrostCleanup`.
2. Check every Roblox `version-*` folder under `%LOCALAPPDATA%\Roblox\Versions`, `%LOCALAPPDATA%\Bloxstrap\Versions`, etc. If a `RobloxPlayerBeta.dll.frost-orig` exists and `RobloxPlayerBeta.dll` is the 58 MB Frost file, delete the live DLL and rename the backup to `RobloxPlayerBeta.dll`.
3. Make sure Roblox is installed by its own bootstrapper. An easy check is to open `%LOCALAPPDATA%\Roblox\Versions`: each version folder should have `RobloxPlayerBeta.exe`, a Roblox-signed `RobloxPlayerBeta.dll` of normal size, and no `.frost-orig`.
4. Remove any Defender exclusions for `%LOCALAPPDATA%\Frost`, `FrostInj.exe`, `Frost.exe`, `Frost-Module.dll`, and Roblox launcher folders (Windows Security > Virus & threat protection > Manage settings > Exclusions, or `Remove-MpPreference`).
5. If `%LOCALAPPDATA%\Frost` is still there, delete it after killing `Frost.exe`, `FrostSetup.exe`, `FrostInj.exe`, `decompiler.exe` and `RobloxPlayerBeta.exe`. Delete `%TEMP%\Frost`. Remove `RunOnce\FrostCleanup` if it is still present.
6. Remove the MCP entries Frost added: `claude mcp remove --scope user frost` for Claude, and the Frost entries in `mcp.json`, `claude_desktop_config.json`, `.cursor`, Codeium/Windsurf and Gemini config files.
7. If you no longer trust the install, log out of Roblox sessions and change the password as a precaution, because `accounts.dat` held Roblox cookies and auth tickets.

If Roblox itself behaves oddly after this, reinstall Roblox from `https://www.roblox.com/download`; a Roblox update also replaces the version folder.

## 12. Reproducing this analysis

`tools/`:

- `extract_bundle.py`: pull the .NET single-file bundle payload out of `FrostSetup.exe`. Then use a .NET decompiler (ILSpy / dnSpy) on `FrostSetup.dll`.
- `dumpmem.py`, `dumpmem2.py`: start a packed EXE normally, wait for its first section to become non-zero (the packer has unpacked it), suspend it, dump `[base, base+SizeOfImage)`, record RIP and module list.
- `dumpdll.py`, `dumpdll2.py`, `winmods.py`: the same for the DLLs. `winmods.py` lists the modules of a running process. `dumpdll2.py` loads `Frost-Module.dll` in a helper process, dumps it, and records module and export lists.
- `rebuild_pe.py`: turn a memory dump into a loadable PE (sections, import directory, entry point). Used for `Frost_unpacked.exe`, `Frost_Module_unpacked.dll`, `decompiler_unpacked.exe`.
- `map_iat.py`: map the reconstructed IAT slots to names.
- `ida_harness.py`: run under `idat.exe -A -S...`; writes `*_overview.json`, `*_functions.tsv`, `*_pseudocode.c`, `*_strings_clean.txt`.
- `ida_probe.py`: targeted xref and decompile probe for a list of addresses (used to produce the four `decompiled/frost-app/probe-*.txt` files).
- `ida_probe2.py`: second probe; creates functions at xref sites when needed, resolves string operands, and dumps pseudocode for a list of functions (used for `probe-server.txt` and the module probes).
- `ida_decompile_fns.py`, `ida_range.py`: dump pseudocode for named functions or for a byte range (used for the decompiler header parsers).
- `scan_refs.py`: scan an unpacked dump for RIP-relative references with byte patterns, then validate each hit with capstone (used for the module's API references).
- `recdis.py`: small recursive-descent disassembler (used for the module's pipe routine after the module IDA database failed).
- `thunk_trace.py`: emulate the module's obfuscated call thunks and print the target address; used to resolve `ReadFile` and `htonl` inside the pipe routine.
- `hijack_hash.py`: extract RCDATA #101 from the hijack DLL and rebuild the two restored chunks (ChaCha20 + `RtlDecompressBufferEx`); prints SHA-256 and SHA-1 for them.
- `ida_disasm_fn.py`: dump the disassembly listing of selected functions (`FROST_RE_FN`); used for the pairing-token and `KRIOS_*` listings.
- `scan_hijack.py`: quick keyword scan for the hijack DLL.
- `build_repo.py`: rebuilds the base files of this folder from `re/`. `re/build_extra.py` adds the decompiler and module extracts, listings, constants and the newer tools.

Rough IDA statistics for the analysed files (including library code):

| File | Functions | Strings |
|---|---|---|
| `RobloxPlayerBeta.dll` (hijack) | 542 | 1,232 |
| `FrostInj.exe` | 1,177 | 654 |
| `Frost.exe` (unpacked) | 11,747 | 44,408 |
| `decompiler.exe` (unpacked) | 21,956 | 7,901 |
| `Frost-Module.dll` (unpacked) | 6,989 | 25,154 |

## 13. Limits and open questions

- This is static analysis only. I did not run Frost, did not let it inject Roblox, and did not send requests to `frostauth-avs.pages.dev` or `api.projectfrost.live`. What those servers return today may differ from what this build saw.
- `Frost-Module.dll`: I read the pairing export, the named-pipe setup and client check, the pipe record format and AES-128-CTR decryption, the callback dispatch and the `_fmm_q` hook layer. Most of its 6,989 functions are Luau runtime, ImGui, cpp-httplib and mbedtls library code and were not read one by one. Open items: the callback that receives the decrypted record (the global slot at `0x7FFB7B38D688` is null in the dump, so the command set is unknown; the client side in `Frost.exe` was not traced), which code calls the cpp-httplib HTTP client, and the internals of the remote spy. The IDA database for the module dump became unusable during probing (IDA internal error 1228), so the pipe listing was made with a capstone recursive-descent disassembler and has a few misaligned `??` spots after calls; `record_format.txt` has the annotated excerpts.
- `decompiler.exe`: the HTTP server, headers and MDB1/JSON batch parser were read. The Luau decompiler itself (ast and luau-lifter crates) was not reviewed, so the quality and behavior of the generated source are not verified here.
- `Frost.exe`: I followed the security-relevant flows (accounts, verify, update, IPC, MCP), not every Tauri command.
- `FrostInj.exe`: 204 patch labels were counted. The individual patches and their Roblox-side checks were not annotated one by one; they depend on the exact Roblox build.
- The original Roblox `RobloxPlayerBeta.dll` (kept as `.frost-orig`) was not decompiled, so the statement that Frost's DLL replaces its code-loading job rests on the matching sizes, the encrypted `.text` on disk and the restoration targets, not on reading the original DLL.
- The update signing algorithm of `api.projectfrost.live` was not decoded.
- The module checks that the pipe client's memory contains a fixed 32-byte value before it reads a record. The record layer has no MAC or signature; the AES-128-CTR key is hard-coded (first 16 bytes of the same marker). I did not trace the pipe client in `Frost.exe`, so what it sends (the command set behind the null callback slot) is not verified.

## 14. Repository layout

```
frost-reverse-engineering/
  README.md
  indicators/
    hashes.txt
    iocs.md
  decompiled/
    installer/                  full FrostSetup C# source + csproj + UI text files
    roblox-hijack/              hijack_decompiled.c (19 functions), env_switch_disassembly.txt
    injector/                   injector_decompiled.c (11 functions), pairing_disassembly.txt
    frost-app/                  probe-network-and-accounts.txt, probe-ipc-and-decompiler.txt,
                                probe-misc.txt, probe-accounts.txt, strings-interesting.txt,
                                mcp-tools-strings.txt
    decompiler/                 strings-server.txt, probe-server.txt,
                                decompiler_server.c (selected server functions)
    frost-module/               strings-overlay-ui.txt, strings-runtime-api.txt,
                                module_decompiled.c (Luau hooks, TCP table resolver),
                                frostwl_disassembly.txt, ipc_pipe_disassembly.txt,
                                decrypted-constants.txt, record_format.txt
  tools/                        scripts listed in section 12
```

Nothing in this repository is affiliated with Frost or Roblox. It exists for detection and removal of the software described here.
