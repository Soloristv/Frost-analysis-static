# Frost executor: live host run (dynamic analysis)

Build: `exec-20261220-210157`  
Roblox target: `version-c1f9d027352b4852` (`0.751.0.7511602`)  
Host: Windows 11 IoT Enterprise LTSC, build 26100, x64, non-admin user, no sandbox/VM.  
Tools: IDA Pro 9.5.0.261026 (`idat.exe`, `win32` debugger backend), Python 3.14, Frida, Win32 Toolhelp/VirtualQueryEx/PSAPI probes.
Run date: 2026-12-21 (local time IST, UTC+5:30).

This is a live host run with two confirmed gaps: the `FrostInj.exe` breakpoint pass
was blocked when Defender began denying reads of the recovered injector, and the Tauri
app (`Frost.exe`) could not be launched for the same reason. Everything below was
observed on this host; static inference is labelled as such. IDA 9.5 headless debugging
was verified with an invalid-PID injector process, not against Roblox.

## Short version

- The existing Froststrap Roblox install launched and joined place
  `123974602339071` without reinstalling or downloading Roblox. Froststrap 2.0.12
  reported `Already up to date`. Roblox PID `1468` stayed in the game for about
  50 minutes with Frost's replacement DLL deployed and no module injected.
- The replacement `RobloxPlayerBeta.dll` is mapped in PID `1468` at
  `0x7FFFEDA90000` (58,388,480 bytes mapped, 7 regions), but it is **absent from
  the normal module list**: Toolhelp/Frida and `K32EnumProcessModulesEx` list 104
  modules and contain `RobloxPlayerBeta.exe` and `webview2loader.dll` only.
- The executable's import thunk for `RobloxPlayerBeta.dll!run` resolves in memory
  to `0x7FFFEDAA1080` = hidden base + `0x11080`. The disk DLL's only export is
  `run` at the same RVA. The DLL is loaded and callable, not merely a stray file
  mapping.
- The hidden-mapping file backing is the deployed Frost replacement DLL
  (`SHA-256 2d521b72…624b7ce`). `.rsrc` and `.reloc` match the disk bytes;
  `.byfron`, `.rdata`, `.data` and `.fptable` differ in relocation/initialization
  bytes (25, 3,824, 434 and 18 bytes respectively across the compared file-backed
  extents). The PE header is the normal ASLR image-base rewrite.
- Static analysis supplies the mechanism for the module-list absence: the DLL's
  init (`sub_180014890`) calls `sub_1800164F0()` (also called by `sub_180014F90`),
  which walks the PEB `Ldr` lists and unlinks the module's
  `LDR_DATA_TABLE_ENTRY` from all three lists. The live module-list omission is
  the expected result of that code path.
- Because `K32EnumProcessModulesEx` does not return `RobloxPlayerBeta.dll`, the
  real injector's `sub_140013DD0("RobloxPlayerBeta.dll", hProcess)` lookup
  returns null in this configuration. The side effect is visible: the injector's
  Hyperion patch block is conditional on that handle; its later remote
  `LoadLibraryW` of `Frost-Module.dll` runs outside that condition and is not
  gated by the lookup. The live injector breakpoint run itself was not completed.
- `FrostInj.exe` was recovered from Frost's AES-GCM cache with the known SHA-256
  `3522140d3af55460e22c4a9573399da20fe9938b3d6929495ba395b4fb421887` (145,408
  bytes). The injector started once under IDA with an invalid PID (80 debugger
  events; the process then exited), but Defender now blocks reads and execution of
  the file (`Behavior:Win32/DefenseEvasion.A!ml`), so it could not be run under IDA
  against Roblox PID `1468`.
- The resident `decompiler.exe` (PID `8572`) was verified live on
  `127.0.0.1:3000`, unauthenticated. Unknown paths return 404. `/decompile`,
  `/decompile/raw` return 400 parser errors on empty bodies; `/decompile/batch`
  accepts a zero-entry `MDB1` body and returns `200 {"count":0,"ok_count":0,"results":[]}`.
  It had only a loopback listening socket, no outbound connection at capture time.

## Artifacts deployed

Version folder: `C:\Users\Rithira\AppData\Roaming\Froststrap\Versions\version-c1f9d027352b4852`

| File | State | Bytes | SHA-256 |
|---|---|---:|---|
| `RobloxPlayerBeta.dll` before run | backed up as `.frost-orig` | 37,858,816 | `639d0964f4ad88202762d3f3f1f2dd523c17958bddb41f5510a8224942d31293` |
| `RobloxPlayerBeta.dll.rosemary-prev` | untouched | 18,353,648 | `2d7dd9c99670a10115f4b6d8a24c2c1adcc4e90b73c8c83752d85583bb1bab74` |
| `RobloxPlayerBeta.dll` deployed | Frost replacement | 58,376,656 | `2d521b72dd87f8196f77a0e5ddd82230930f4dd99511c12ad3c3c65fe624b7ce` |
| `FrostInj.exe` recovered | build folder copy (Defender-blocked) | 145,408 | `3522140d3af55460e22c4a9573399da20fe9938b3d6929495ba395b4fb421887` |
| `Frost-Module.dll` used for helper inject | verified copy | 9,106,432 | `ab8bb2779a788b16d51b047e612681714700bbf272db8aefab046f43f43554d5` |

The installed `Frost-Module.dll` build copy carries a deny ACE for `Everyone`, which is
why an already-accessible identical copy was used for the helper load. The original
DLL was backed up before replacement; `.rosemary-prev` was not modified.

## Timeline (2026-12-21, local time)

| Time | Event |
|---|---|
| 18:17:42 | Snapshot and backup of the Roblox DLL and Frost build files. No Roblox/Frost process running. |
| 18:19:57 | Operator launched Roblox (PID 1232). It stayed on the home screen; `RobloxPlayerBeta.dll` was not in the module list. The DLL file was already open by the process, so replacing it required a clean relaunch. |
| 18:22:13–18:22:24 | Stopped the home-screen instance, deployed Frost's replacement DLL, relaunched PID 10016. |
| 18:22:56 | PID 10016 joined place `123974602339071`. It stayed in the game for about 6 minutes. |
| 18:29:26–18:29:37 | Missing `FrostInj.exe` was recovered from Frost's encrypted cache. Helper `LoadLibraryW` load of `Frost-Module.dll` completed in 11.03 s at base `0x7FFFF4590000`; pipe `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_10016` appeared. The module log records `lua_State=0x25600000000`, a `WaitingHybridScriptsJob` hook, one client VM, and 12 scripts executed. A `decompiler.exe` (PID 8572) was created at 18:29:38 with PID 10016 as its parent. |
| 18:30:02 | Roblox PID 10016 gone. `Logs.log` ends with `[CloneGuard] launcher missing (Frost.exe) - terminating client`, followed by `[CloneGuard] repack/clone signal raised - terminating client`; no exception dump or WER report remains, so the precise faulting instruction was not captured. This was the helper-injection path. |
| 18:32:13 | Relaunched through Froststrap CLI with the pinned version and `--game-shortcut 123974602339071`; exit code 0, Roblox PID 1120. Froststrap logged `Already up to date` and `Started Roblox`. |
| 18:32:21 | PID 1120 joined place `123974602339071`, job `a6128727-ee4f-4713-b9f4-1eac4b4b6b73`. |
| 19:06:18–19:06:25 | `Logs.log` was last written during PID 1120's module segment (`[Scheduler] module build 21:01:26`, `WaitingHybridScriptsJob`, `lua_State`, scripts) after the earlier untraced real `FrostInj` attempt. `Logs.log` ends with `[Heap] memory pid=1120`; there is no CloneGuard termination line for PID 1120. Crashpad recorded session end at 19:06:24.685 and the player log's last heartbeat is 19:06:11.646. |
| 19:10:13 | Froststrap launched Roblox PID `1468` for this pass (`Already up to date`, exit 0). Joined place `123974602339071` at 19:10:22, job `b12e41f0-3769-46ee-85cd-8c47fbf2d2be`, server `43.216.5.236`. |
| 19:11–19:17 | Defender repeatedly detected `builds\exec-20261220-210157\FrostInj.exe` and copies under `re\dyn\hostrun` as `Behavior:Win32/DefenseEvasion.A!ml`. Reads of the 145,408-byte file failed, and staging copies disappeared. Two UAC requests to add an exclusion were cancelled/timed out; no exclusion was added (non-admin session). |
| 19:22–19:54 | Read-only live probes on PID `1468`: Frida module list (104), `VirtualQueryEx`/`GetMappedFileNameW` map, `K32EnumProcessModulesEx`, in-memory PE header parse, IAT read, byte comparison with the disk replacement DLL, and thread-start query (access denied). |
| 19:42–19:53 | Live decompiler probes on PID `8572`: loopback `127.0.0.1:3000` listening only; `/decompile`, `/decompile/raw`, `/decompile/batch` respond without authentication; empty `MDB1` batch returns a 200 JSON result. |
| 20:00:21–20:00:46 | Cleanup and restore. PID `1468` did not exit within 10 s of `CloseMainWindow` and was terminated; decompiler PID `8572` was stopped; the empty staging folder under the version directory was removed. `RobloxPlayerBeta.dll.frost-orig` was copied over `RobloxPlayerBeta.dll`; restored SHA-256 `639d0964f4ad88202762d3f3f1f2dd523c17958bddb41f5510a8224942d31293` (37,858,816 bytes). `.rosemary-prev` remained `2d7dd9c99670a10115f4b6d8a24c2c1adcc4e90b73c8c83752d85583bb1bab74`. |

## What was verified live

1. **Launcher and install.** Froststrap 2.0.12's `--player --roblox-version
   version-c1f9d027352b4852 --game-shortcut 123974602339071` launches the existing
   client, reports `Already up to date`, resolves the place ID from the deeplink,
   and starts Roblox. No version files were downloaded.
2. **Hidden DLL mapping.** A full `VirtualQueryEx` + `GetMappedFileNameW` map of
   PID `1468` found a mapped image at `0x7FFFEDA90000` backed by
   `\Device\HarddiskVolume2\Users\Rithira\AppData\Roaming\Froststrap\Versions\version-c1f9d027352b4852\RobloxPlayerBeta.dll`:
   allocation base `0x7FFFEDA90000`, 7 regions, 58,388,480 bytes,
   `in_module_list:false`. Protections in order: `0x2, 0x20, 0x2, 0x4, 0x2, 0x2, 0x2`
   (read-only, execute/read, read-only, read/write, then three read-only regions).
   `K32EnumProcessModulesEx(..., LIST_MODULES_ALL)` returned 104 modules and omitted
   it; Frida's module list was also 104 and omitted it.
3. **It is the real DLL, and it is imported.** In-memory header at the hidden base
   parses as x64 PE: 6 sections, `SizeOfImage=58,720,256`, entry RVA `0x17350`,
   one export `run` at RVA `0x11080`, export directory at RVA `0x47B70` (76 bytes).
   The EXE's `RobloxPlayerBeta.dll!run` IAT slot (RVA `0x9974242`) reads
   `0x7FFFEDAA1080` in PID `1468`, matching hidden base + `0x11080`. The image-base
   field in memory is `0x7FFFEDA90000` because the Windows loader rewrites that field
   under ASLR; `kernel32.dll` shows the same rewrite, so it is not evidence of a
   custom mapper.
4. **Hidden byte range backing.** Comparing the mapped image's file-backed extents
   with the disk DLL: `.rsrc` and `.reloc` are byte-equal; `.byfron` differs in 25
   bytes and `.rdata` in 3,824 bytes. This is consistent with normal relocation and
   init writes, not a different payload. The disk file hash is Frost's replacement
   hash `2d521b72…624b7ce`.
5. **Mechanism of module-list absence (static + live).** The DLL's `sub_180014890`
   init ends with `sub_180014540`, `sub_180015430`, `sub_1800157A0`,
   `sub_1800164F0`, `sub_180015FD0`. `sub_1800164F0` reads `PEB->Ldr`, iterates the
   three loader lists at offsets `0x10`, `0x20`, and `0x30`, compares each entry's
   `DllBase` (entry offset `+0x30`) with `hModule`, and unlinks matches. The live
   result matches that code: the image is still mapped and import-resolved, while
   module enumeration no longer sees it.
6. **Injector lookup outcome (static + API replay).** `sub_140013DD0` calls
   `K32EnumProcessModulesEx(hProcess, ..., LIST_MODULES_ALL)`, compares
   `K32GetModuleBaseNameA` against the requested name, and returns the matching base.
   Replaying that API against PID `1468` returned no `RobloxPlayerBeta.dll` entry.
   Therefore a real `FrostInj` run in this configuration sees `v36 = null`, skips
   the `RobloxPlayerBeta.dll` Hyperion-patch loop, and still reaches
   `sub_1400114C0("Frost-Module.dll", hProcess)` (which is outside the null check).
   This is a control-flow conclusion from the pseudocode plus the live API result;
   the instrumented injector run did not execute to confirm the printout.
7. **Module helper path (earlier).** Loading `Frost-Module.dll` with a minimal
   `LoadLibraryW` helper into PID 10016 succeeded (`0x7FFFF4590000`, image size
   22,687,744; pipe `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_10016`). The
   module's own log shows it initialized (`WaitingHybridScriptsJob` hooked,
   `lua_State=0x25600000000`, 12 script runs). PID 10016 then exited with
   `[CloneGuard] launcher missing (Frost.exe) - terminating client`; that path skips
   FrostInj's patch stages and is not representative of a normal injector run.
8. **Injector under IDA (invalid-PID control).** IDA 9.5 headless `win32` debugging
   loaded and started `FrostInj.exe` with `--pid 999999`; the probe recorded 80
   debugger events (process start, thread starts/exits) and the process ended under
   the debugger (IDA reported exit code `-1`). This verifies the debugger backend,
   not the Roblox interaction. The database was rebased by that session, so later
   live tracing must compute breakpoints from the live module base (RVA + base), not
   static addresses.
9. **Defender behavior.** Defender detects the recovered injector as
   `Behavior:Win32/DefenseEvasion.A!ml` (threat `2147738096`) when IDA, PowerShell,
   or rg reads it. `Get-MpThreatDetection` recorded repeated successful detections
   against the build copy and copies under `re\dyn\hostrun`; reads failed with
   “contains a virus or potentially unwanted software.” The file remains present by
   metadata but cannot be staged, read, or executed in this non-admin session.
   `Get-MpComputerStatus` reports real-time, behavior, IOAV and script scanning all
   enabled. Frost's installer normally requests exclusions for the Roblox roots and
   its own folder/process names; `.defender-roots` lists only nine launcher folders,
   not the build folder, and non-admin `Get-MpPreference` cannot display exclusions.
   No exclusion was successfully added during this pass.
10. **Decompiler live listener.** PID `8572` (`decompiler.exe`, started by the
    module from the helper path) listens on `127.0.0.1:3000` and has no other TCP
    endpoint. GET `/` and `/health` return 404. `POST /decompile` and
    `/decompile/raw` with an empty body return
    `400 bad request: deserialize: Parsing Error: Error { input: [], code: Eof }`.
    `POST /decompile/batch` accepts a zero-entry `MDB1` batch
    (`4d4442310100000000000000`) without auth and returns
    `200 {"count":0,"ok_count":0,"results":[]}`. This confirms the loopback API is
    live and unauthenticated, matching the static handler analysis.

## False-positive controls applied

- A process path or command line alone was not counted as behavior. Froststrap's
  `Already up to date` line and absence of new version files were checked before
  ruling out a download.
- `Frost-Module.dll` presence was confirmed independently by loader base, image
  size, pipe creation, and the static hash of the file loaded.
- The module-list omission was not inferred from Toolhelp alone: a full memory map
  shows the DLL mapping and its path, the in-memory PE header and EXE IAT resolve
  the export, and the disk hash matches Frost's replacement.
- The side-by-side hidden mapping was not treated as proof of a manual mapper:
  kernel32's in-memory `ImageBase` is also rewritten, and `.rsrc`/`.reloc` match
  the disk file.
- The earlier 25-second crash is labelled as the helper-load path, not Frost's
  normal injector; PID 1120's later 19:06 exit is recorded separately without a
  faulting-module claim because Crashpad produced no dump/WER event on this host.
- `127.0.0.1:3000` and Frost's local logs were not called malicious by themselves.
  No claim of infostealer behavior or malicious network traffic is made from this
  pass; no account credentials, cookies, `accounts.dat`, `.key`, or Roblox tokens
  were read, copied, or included.
- An empty `MDB1` batch contains no game bytecode or user data and only exercises
  the request parser; the non-empty decompile path was not needed for this report.

## Open items and limits

1. **Live injector breakpoints (blocked).** The recovered `FrostInj.exe` cannot be
   read or launched in this non-admin session because Defender removes/blocks it.
   Retry only after the operator explicitly restores an exclusion or runs in an
   environment where the file is readable. The tracer is updated to derive the
   live module base after `PROCESS_STARTED` and set breakpoints at
   `base + (static_va - 0x140000000)`, but it has not run against Roblox.
2. **Exact patch counts and whether the injector prints `RobloxPlayerBeta.dll`
   not found.** Not captured from a live injector run. The API replay and
   pseudocode predict the lookup is null and the Hyperion stage is skipped; this
   needs the breakpoint pass to confirm the printed message and final module
   injection outcome.
3. **Frost.exe MCP server (not tested).** The app could not be launched for the
   same Defender reason. Its `--mcp` stdio behavior remains static-only evidence.
4. **Thread-start attribution.** `NtQueryInformationThread(ThreadQuerySetWin32StartAddress)`
   returned `0xC0000022` for all 74 Roblox threads, so per-thread entry addresses
   into the hidden DLL could not be listed. The IAT resolution and module's own
   log are the positive evidence; absence of thread-start hits is not claimed.
5. **Crash attribution.** No WER/Application Error event or minidump for PID 10016
   or 1120 was found; Crashpad only logged session teardown. The faulting module
   and exception code remain unknown. `Logs.log`'s CloneGuard messages explain the
   helper-path termination at the application level, not the OS fault.
6. **Deeper IPC/network and MCP correlation.** No active Frost-Module pipe exists
   in PID 1468 (FrostInj did not inject it), so the live module pipe protocol and
   MCP tool traffic could not be captured in this session.

## Reproduction notes

- Froststrap join command (existing install, no reinstall):
  `froststrap.exe --player --roblox-version version-c1f9d027352b4852 --game-shortcut 123974602339071`
- IDA probe (works without touching Roblox):
  `idat.exe -A -S"ida_probe_debug.py" -L"ida_probe_debug_ida.log" FrostInj.exe.i64`
- Hidden-DLL map and import probe:
  `python memmap_probe.py 1468 memmap_preinject_1468.json` and
  `python psapi_iat_probe.py 1468 psapi_iat_1468.json`
- Decompiler live check:
  `python decompiler_live_probe.py` and `decompiler_routes_probe.py`
- All runtime logs, scripts, databases and restore copies for this pass live under
  `%LOCALAPPDATA%\Frost\re\dyn\hostrun\`. They are not committed to this repository.
- The deployed replacement DLL was restored from `.frost-orig` after the target
  process was closed; the post-restore SHA-256 matches the backed-up original.

Nothing in this repository is affiliated with Frost or Roblox. It exists for
detection, analysis and removal of the software described here.
