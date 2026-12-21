# Frost executor: live host run (dynamic analysis)

Build: `exec-20261220-210157`  
Roblox target: `version-c1f9d027352b4852` (`0.751.0.7511602`)  
Host: Windows 11 IoT Enterprise LTSC, build 26100, x64, non-admin user, no sandbox/VM.  
Tools: IDA Pro 9.5.0.261026 (`idat.exe`, `win32` debugger backend), Python 3.14, Frida, Win32 Toolhelp/VirtualQueryEx probes.  
Run date: 2026-12-21 (local time IST, UTC+5:30).

This is a partial dynamic pass. It records what was observed live and separates it
from static inference. The live breakpoint pass against the Roblox process was not
completed before this report was published.

## Short version

- The existing Froststrap Roblox install launched and joined a real place without
  reinstalling or downloading Roblox. Froststrap 2.0.12 reported `Already up to date`.
- Frost's replacement `RobloxPlayerBeta.dll` was deployed for the run. Roblox ran in
  a game for about 6.5 minutes with it on disk before any module was injected.
- `FrostInj.exe` was missing from the installed build folder. It was recovered from
  Frost's own encrypted build cache and its SHA-256 matched the static-analysis copy.
- Because the injector was initially missing, Frost-Module.dll was loaded once with a
  minimal `LoadLibraryW` helper, not with FrostInj. Roblox exited about 25 seconds
  after that module load. That path bypasses FrostInj's patch stages; it is not
  evidence of how Frost behaves normally.
- IDA 9.5 headless debugging was verified: `win32` backend loaded, a process was
  started, and `PROCESS_STARTED` was received. Breakpoints were not yet set on the
  live Roblox process.

## Artifacts deployed

Version folder: `C:\Users\Rithira\AppData\Roaming\Froststrap\Versions\version-c1f9d027352b4852`

| File | State | Bytes | SHA-256 |
|---|---|---:|---|
| `RobloxPlayerBeta.dll` before run | backed up as `.frost-orig` | 37,858,816 | `639d0964f4ad88202762d3f3f1f2dd523c17958bddb41f5510a8224942d31293` |
| `RobloxPlayerBeta.dll.rosemary-prev` | untouched | 18,353,648 | `2d7dd9c99670a10115f4b6d8a24c2c1adcc4e90b73c8c83752d85583bb1bab74` |
| `RobloxPlayerBeta.dll` deployed | Frost replacement | 58,376,656 | `2d521b72dd87f8196f77a0e5ddd82230930f4dd99511c12ad3c3c65fe624b7ce` |
| `FrostInj.exe` recovered | placed in build folder | 145,408 | `3522140d3af55460e22c4a9573399da20fe9938b3d6929495ba395b4fb421887` |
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
| 18:22:56 | PID 10016 joined place `123974602339071` (`a612...` first run used job `56bf8d73-eaa3-4081-89da-be98d601d8c7`). It stayed in the game for about 6 minutes. |
| 18:29:26–18:29:37 | Missing `FrostInj.exe` was recovered from Frost's encrypted cache. Helper `LoadLibraryW` load of `Frost-Module.dll` completed in 11.03 s at base `0x7FFFF4590000`. The module pipe `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_10016` was present immediately afterward. |
| 18:30:02 | Roblox PID 10016 gone; crash-handler log last written 18:30:02 (about 25 s after module load). Operator confirmed `it crashed`. |
| 18:32:13 | Relaunched through Froststrap CLI with the pinned version and `--game-shortcut 123974602339071`; exit code 0, Roblox PID 1120. Froststrap logged `Already up to date` and `Started Roblox`. |
| 18:32:21 | PID 1120 joined place `123974602339071`, job `a6128727-ee4f-4713-b9f4-1eac4b4b6b73`, at `10.32.32.206`. |
| 18:58:25 | Private local source archive written. Report published; archive not added to this repository. |

## What was verified live

1. Roblox's `RobloxPlayerBeta.exe` has exactly one normal import:
   `RobloxPlayerBeta.dll!run`. The replacement DLL is 58,376,656 bytes and exports
   `run`. A game session can run with that DLL deployed and no Frost-Module load.
2. On both game joins, the normal Toolhelp module list contained only
   `RobloxPlayerBeta.exe` and `webview2loader.dll` from the version folder. It did not
   contain `RobloxPlayerBeta.dll` even while the process was in a place. FrostInj's
   module lookup enumerates the same kind of module list and requires an exact
   `RobloxPlayerBeta.dll` basename. Whether this check fails in this configuration
   was not yet tested against the live process.
3. Helper injection of `Frost-Module.dll` into PID 10016 succeeded at the loader level:
   `LoadLibraryW` returned module base `0x7FFFF4590000`, image size 22,687,744 bytes,
   and the module's `1DFA..._<pid>` named pipe appeared. The pipe was not present in
   the same instant the loader returned; checking only that instant produces a false
   negative.
4. Roblox exited after that helper load. A crash-handler session-end record exists,
   but the exact faulting module/exception has not been isolated. Because this load
   skipped FrostInj's patch stages, this is a finding about the helper path, not a
   clean measurement of Frost's normal injection.
5. Froststrap 2.0.12's `--player --roblox-version version-c1f9d027352b4852
   --game-shortcut 123974602339071` launches the already-installed client, reports
   `Already up to date`, resolves the place ID from the deeplink, and starts Roblox.
   Its logs show metadata GETs (Froststrap config, Roblox version/manifest); no
   Roblox reinstall occurred.
6. `FrostInj.exe` was previously quarantined by Defender when stored under `re\ida`
   (Defender detection history, 2026-12-21 11:55:49). Recovery from Frost's own cache
   produced the known 145,408-byte injector with matching SHA-256. The injector was
   restored to the Frost build folder and the static database copy kept there too.
7. IDA 9.5.0.261026 `idat.exe` loads `win32` debugger successfully
   (`load_debugger('win32')=True`); `windbg` is not available on this host. A probe
   start returned `start_process=1` and event 1 (`PROCESS_STARTED`). The probe script
   then hit an API mismatch (`PROCESS_EXITED` lives in `ida_idd`, not `ida_dbg`), so
   the event loop needs that one-line fix before the live target run.

## False-positive controls applied

- A process path or command line alone was not counted as behavior. Froststrap's
  `Already up to date` line and absence of new version files were checked before
  ruling out a download.
- `Frost-Module.dll` presence was confirmed independently by loader base, image
  size, pipe creation, and the static hash of the file loaded.
- The absence of a pipe at the instant `LoadLibraryW` returned was checked again
  after module init and was not reported as "no IPC".
- The injected module crash is labelled as occurring on the helper path, not as a
  confirmed defect of Frost's normal injector.
- `127.0.0.1`, Roblox auth/game endpoints, Discord RPC and the local decompiler pipe
  were not treated as suspicious by themselves. No claim of malicious network
  behavior is made from this run.
- No account credentials, cookies, `accounts.dat`, `.key`, or Roblox tokens were
  read, copied, or included in this report.

## Open items

1. Run the recovered `FrostInj.exe --pid <roblox-pid>` against a fresh game process
   under IDA 9.5 with breakpoints on its patch-check loop and post-patch reporting.
   Record patched/skipped counts and whether `RobloxPlayerBeta.dll` is found.
2. Fix the probe's event constants (`ida_idd`), then attach/instrument the real
   injector and Frost.exe. Confirm whether the 25-second exit reproduces only on the
   helper path.
3. Determine whether the Frost hijack DLL is hidden/unlinked from the PEB module
   list after load, or whether Roblox resolves `RobloxPlayerBeta.dll!run` without
   registering it in Toolhelp. A full `VirtualQueryEx` + `GetMappedFileNameW` map of
   the live process will settle this.
4. Capture the crash dump or WER record for PID 10016 and attribute the exit.
5. Complete the module IPC, MCP and network correlation pass before drawing any
   infostealer/malware conclusion from dynamic evidence.

## Reproduction notes

- Froststrap join command (existing install, no reinstall):
  `froststrap.exe --player --roblox-version version-c1f9d027352b4852 --game-shortcut 123974602339071`
- IDA probe: `idat.exe -A -S"ida_probe_debug.py" -L"ida_probe_debug_ida.log" FrostInj.exe.i64`
  (never run the IDA database from a folder that is not Defender-excluded when the
  original `FrostInj.exe` is present).
- All runtime logs, scripts, databases and restore copies for this pass live under
  `%LOCALAPPDATA%\Frost\re\dyn\hostrun\`. They are not committed to this repository.

Nothing in this repository is affiliated with Frost or Roblox. It exists for
detection, analysis and removal of the software described here.
