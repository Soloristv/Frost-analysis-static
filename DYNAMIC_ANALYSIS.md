# Frost executor: live host run (dynamic analysis)

Build: `exec-20261220-210157`  
Roblox target: `version-c1f9d027352b4852` (`0.751.0.7511602`)  
Host: Windows 11 IoT Enterprise LTSC, build 26100, x64; live host, no sandbox/VM. The first pass ran in a non-admin session; the final injector breakpoint pass ran in an elevated session with Defender real-time, behavior and IOAV protection temporarily disabled by the operator (no exclusion was added).
Tools: IDA Pro 9.5.0.261026 (`idat.exe`, `win32` debugger backend), Python 3.14, Frida, Win32 Toolhelp/VirtualQueryEx/PSAPI probes.
Run date: 2026-12-21 (local time IST, UTC+5:30).

Everything below was observed on this host; static inference is labelled as such. The live
injector breakpoint pass against Roblox was completed on a fresh PID (`9080`) after the
operator enabled an elevated session and disabled Defender; the Tauri app (`Frost.exe`) was
not launched in this pass.

## Short version

- The existing Froststrap Roblox install launched and joined place
  `123974602339071` without reinstalling or downloading Roblox. Froststrap 2.0.12
  reported `Already up to date`. Roblox PID `1468` stayed in the game for about
  50 minutes with Frost's replacement DLL deployed and no module injected.
- The replacement `RobloxPlayerBeta.dll` is mapped in PID `1468` at
  `0x7FFFEDA90000` (58,388,480 bytes mapped, 7 regions), but it is **absent from
  the normal module list**: Toolhelp/Frida and `K32EnumProcessModulesEx` list 104
  modules and contain `RobloxPlayerBeta.exe` and `webview2loader.dll` only.
  The same result was reproduced on the second live target, PID `9080`:
  PSAPI listed 98 modules, omitted `RobloxPlayerBeta.dll`, and the hidden mapping
  was again at `0x7FFFEDA90000` (7 regions, 58,388,480 bytes,
  `in_module_list:false`).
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
- **Live injector trace (IDA 9.5, PID 9080).** Staged `FrostInj.exe --pid 9080`
  ran under the `win32` debugger with breakpoints at `live_base + RVA`
  (`0x7FF7D2640000` live base). The trace hit 20 breakpoints: `main` once,
  `output` 11 times, `module_lookup` 4 times, `patch_check` 3 times,
  `module_inject` once, and `hyperion_write` **0** times.
  - The three patch checks were all signature mismatches, so the injector printed
    `[*] base 0x7FF60E2E0000, 0 patched, 3 skipped` and
    `[!] nothing was patched, the target's own checks are still live`.
    Targets: `yaraScan` @ RVA `0x53C4490`, `sizeGateJb` @ RVA `0x0`,
    `moduleGateJz` @ RVA `0x32B5E26`.
  - `sub_140013DD0("RobloxPlayerBeta.dll", hProcess)` was called; the Hyperion
    patch stage was skipped. The injector prints no "not found" line for this
    lookup; there is no `[*] hyperion base …` output and no `hyperion_write` hit.
  - `sub_1400114C0("Frost-Module.dll", hProcess)` ran. The injector found the
    staged module file, resolved `kernel32.dll`/`LoadLibraryW`, injected, and
    observed `Frost-Module.dll` loaded at `0x7FFFEC4E0000`. The `FROSTWL` pairing
    attestation then failed: `[!] pairing: FROSTWL mismatch (module is not the one
    this build pairs with)`, `[!] pairing attestation failed - module is not
    trusted`, `[!] injection failed`. The debuggee then blocked on its
    "Failed to Inject!" message box until the 90 s trace cap ended it.
  - Roblox PID `9080` stopped logging at `22:42:52.503` local, 2.44 s after the
    module-loaded hit and 2.60 s before the pairing-mismatch print; Crashpad
    logged session end at `22:43:03.638` and produced no minidump. No WER
    Application Error event was recorded. The exact faulting module/exception is
    unknown.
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
| `FrostInj.exe` recovered | extracted from recovered `build.zip`; staged next to `Frost-Module.dll` for the live run (staging removed after run) | 145,408 | `3522140d3af55460e22c4a9573399da20fe9938b3d6929495ba395b4fb421887` |
| `Frost-Module.dll` used | verified copy; helper inject into PID 10016 and staged next to `FrostInj.exe` for the PID 9080 run | 9,106,432 | `ab8bb2779a788b16d51b047e612681714700bbf272db8aefab046f43f43554d5` |

The installed `Frost-Module.dll` build copy carries a deny ACE for `Everyone`, which is
why an already-accessible identical copy was used for the helper load and staged for the
injector trace. The original DLL was backed up before replacement; `.rosemary-prev` was not
modified.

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
| 22:41:57–22:42:01 | Elevated session, Defender real-time/behavior/IOAV off (`Get-MpComputerStatus`: false/false/false), no exclusion added. Replacement DLL redeployed (`pre_sha=639d0964…`, `post_sha=2d521b72…`). Froststrap CLI (`--player --roblox-version version-c1f9d027352b4852 --game-shortcut 123974602339071`) reported `Already up to date`, started Roblox PID `9080` at 22:42:00.012, exit code 0. |
| 22:42:02–22:42:27 | PID 9080 loaded and joined place `123974602339071` at 22:42:09.324 (job `7b0a3ce3-4eca-48a2-8ffb-ec620c1b8cc8`, server `10.37.9.227`); player log lines show `UgcExperienceController: join: initialized` at 22:42:08.554 and `! Joining game …` at 22:42:09.324. Read-only probes at 22:42:22–22:42:24: PSAPI `K32EnumProcessModulesEx` 98 modules, omitting `RobloxPlayerBeta.dll`; `VirtualQueryEx` shows hidden mapping at `0x7FFFEDA90000` (7 regions, 58,388,480 bytes, `in_module_list:false`); EXE IAT `RobloxPlayerBeta.dll!run` slot resolves to `0x7FFFEDAA1080`. |
| 22:42:45.623–22:44:15.9 | IDA 9.5 live trace of `staged\FrostInj.exe --pid 9080` (debuggee PID `1268`, live base `0x7FF7D2640000`). Trace `t=0` maps to JSONL creation at 22:42:45.623. `main` hit at `t=3.394`; `RobloxPlayerBeta.exe` lookup at `t=3.448`; 3 `patch_check` hits at `t=4.003`, `4.017`, `4.031` (all mismatches); `module_inject` hit at `t=4.195`; `RobloxPlayerBeta.dll` lookup at `t=4.045`; `kernel32.dll` lookup at `t=4.234`; `Frost-Module.dll` lookup at `t=4.317`; module-loaded output at `t=4.438` (22:42:50.061, base `0x7FFFEC4E0000`); pairing-mismatch output at `t=9.476` (22:42:55.099); attestation-failed at `t=9.514`; injection-failed at `t=9.532`. Loop ended at the 90 s cap (`t=90.223`) because the debuggee was blocked on its message box. |
| 22:42:52.503–22:43:03.699 | Roblox PID 9080 player log last line at 22:42:52.503 (file last write 22:42:53.246); Crashpad handler logged session ID at 22:43:03.638 and `Will not add to session state` at 22:43:03.699; no minidump, no WER Application Error event. |
| 22:46:49 | Cleanup and restore. No Roblox/Frost/IDA/FrostInj/decompiler processes remained; `RobloxPlayerBeta.dll.frost-orig` copied over `RobloxPlayerBeta.dll` (SHA-256 `639d0964…`, 37,858,816 bytes); `.rosemary-prev` unchanged (`2d7dd9c9…`); staging directory `re\dyn\hostrun\staged` removed. Defender was left in the state the operator set (off); the analysis did not re-enable or add exclusions. |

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
   it; Frida's module list was also 104 and omitted it. PID `9080` reproduced this:
   98 modules, `RobloxPlayerBeta.dll` omitted, same hidden base and extent.
3. **It is the real DLL, and it is imported.** In-memory header at the hidden base
   parses as x64 PE: 6 sections, `SizeOfImage=58,720,256`, entry RVA `0x17350`,
   one export `run` at RVA `0x11080`, export directory at RVA `0x47B70` (76 bytes).
   The EXE's `RobloxPlayerBeta.dll!run` IAT slot (RVA `0x9974242`) reads
   `0x7FFFEDAA1080` in PID `1468` and `0x7FFFEDAA1080` in PID `9080` (EXE base
   `0x7FF60E2E0000`), matching hidden base + `0x11080`. The image-base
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
6. **Live injector trace under IDA 9.5 (PID 9080).** `FrostInj.exe` was extracted
   from the recovered `build.zip`, staged beside `Frost-Module.dll`, and launched
   by `idat.exe` (`-A`, `win32` debugger) with `--pid 9080`. Breakpoints were set
   at live `FrostInj` base + RVAs: `0x10020` output, `0x13160` main, `0x13B90`
   signature check, `0x13DD0` remote module lookup, `0x13AD0` Hyperion write,
   `0x114C0` remote module inject. All six installed (`bpt_qty=6`). Captured
   output (format string at function entry + register args):

   | # | Format | Arguments / meaning |
   |---:|---|---|
   | 1 | `[*] target pid %lu%s\n` | `9080`, empty suffix |
   | 2 | `[!] %s @ 0x%llX: signature mismatch, skipped\n` | `yaraScan`, `0x53C4490` |
   | 3 | `[!] %s @ 0x%llX: signature mismatch, skipped\n` | `sizeGateJb`, `0x0` |
   | 4 | `[!] %s @ 0x%llX: signature mismatch, skipped\n` | `moduleGateJz`, `0x32B5E26` |
   | 5 | `[*] base 0x%llX, %d patched, %d skipped\n` | `0x7FF60E2E0000`, 0 patched, 3 skipped |
   | 6 | `[!] nothing was patched, the target's own checks are still live\n` | — |
   | 7 | `[*] module %ls\n` | wide path argument (narrow reader captured only leading `C`; injection then loaded staged `Frost-Module.dll`) |
   | 8 | `[*] %s loaded at 0x%llX\n` | `Frost-Module.dll`, `0x7FFFEC4E0000` |
   | 9 | `[!] pairing: FROSTWL mismatch (module is not the one this build pairs with)\n` | — |
   | 10 | `[!] pairing attestation failed - module is not trusted\n` | — |
   | 11 | `[!] injection failed\n` | — |

   `module_lookup` hits (4): `RobloxPlayerBeta.exe` (`t=3.448`),
   `RobloxPlayerBeta.dll` (`t=4.045`), `kernel32.dll` (`t=4.234`),
   `Frost-Module.dll` (`t=4.317`), all with `hProcess=0x18c`. `patch_check`
   targets (3): `0x7FF6136A4490`, `0x7FF60E2E0000`, `0x7FF611595E26`.
   `hyperion_write` hits: 0. `module_inject` hit: 1, `std::string` argument
   `Frost-Module.dll`. After output 11 the injector entered its
   `MessageBoxA("Failed to Inject!")` path; the trace loop ended at the 90 s cap
   (`loop_end`, state still suspended), so no `[*] done` line was reached.
7. **Injector lookup outcome (static + live API replay + live trace).**
   `sub_140013DD0` calls `K32EnumProcessModulesEx(hProcess, ..., LIST_MODULES_ALL)`,
   compares `K32GetModuleBaseNameA` against the requested name, and returns the
   matching base. Replaying that API against PID `1468` and PID `9080` returned no
   `RobloxPlayerBeta.dll` entry. The live trace confirms the resulting control flow:
   the `RobloxPlayerBeta.dll` lookup was executed, no Hyperion-patch output or
   `hyperion_write` call happened, and the injector still called
   `sub_1400114C0("Frost-Module.dll", hProcess)` (outside the null check). The
   injector prints no dedicated "module not found" line for this lookup; the only
   printed consequence is the absence of the `[*] hyperion base …` line and the
   `0 patched, 3 skipped` summary.
8. **Module helper path (earlier).** Loading `Frost-Module.dll` with a minimal
   `LoadLibraryW` helper into PID 10016 succeeded (`0x7FFFF4590000`, image size
   22,687,744; pipe `\\.\pipe\1DFA5F1F06D459BADF777A4FE2AF6E0F_10016`). The
   module's own log shows it initialized (`WaitingHybridScriptsJob` hooked,
   `lua_State=0x25600000000`, 12 script runs). PID 10016 then exited with
   `[CloneGuard] launcher missing (Frost.exe) - terminating client`; that path skips
   FrostInj's patch stages and is not representative of a normal injector run.
9. **Injector under IDA (controls).** An earlier invalid-PID control
   (`--pid 999999`, `ida_probe_debug.py`) recorded 80 debugger events (process
   start, thread starts/exits) and the process ended under the debugger (IDA
   reported exit code `-1`). That database session rebased the image, so the live
   tracer derives every breakpoint as `live_base + (static_va - 0x140000000)`.
   A first tracer smoke run (`--pid 999999`, pre-fix) hit `main` and `output` but
   read empty format strings; a second control (`--pid 999998`, post-fix)
   captured the exact formats `[*] target pid %lu%s\n` (arg 999998) and
   `[!] OpenProcess failed (%lu), run as admin\n` (arg 87), proving the format/arg
   capture path before the live run. All three runs used the same 145,408-byte
   `FrostInj.exe` hash.
10. **Defender behavior and operator-controlled session.** In the earlier
    non-admin session, Defender detected the recovered injector as
    `Behavior:Win32/DefenseEvasion.A!ml` (threat `2147738096`) when IDA, PowerShell,
    or rg read it; reads failed with "contains a virus or potentially unwanted
    software", and staged copies disappeared. `Get-MpThreatDetection` recorded
    successful detections against the build copy and copies under `re\dyn\hostrun`.
    In the elevated session, `Get-MpPreference` showed six exclusions
    (`C:\Users\Rithira\AppData\Local\Real`,
    `C:\Users\Rithira\AppData\Local\Real\data\staging`,
    `C:\Users\Rithira\AppData\Local\ScriptBlox`,
    `C:\Users\Rithira\AppData\Local\Temp\Real.dll`,
    `C:\Users\Rithira\Downloads\def-not`,
    `C:\Users\Rithira\Downloads\NEXOMIA`); none covered the Frost build or
    `re\dyn\hostrun`, and no exclusion was added during this analysis. The operator
    temporarily disabled real-time, behavior and IOAV protection
    (`Get-MpComputerStatus`: all false) for the live trace; the analysis left those
    settings as the operator set them.
11. **Decompiler live listener.** PID `8572` (`decompiler.exe`, started by the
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
  the export, and the disk hash matches Frost's replacement. The same hidden
  mapping was reproduced on a second, fresh Roblox process (PID 9080), so it is not
  a one-off PID 1468 artifact.
- The side-by-side hidden mapping was not treated as proof of a manual mapper:
  kernel32's in-memory `ImageBase` is also rewritten, and `.rsrc`/`.reloc` match
  the disk file.
- Injector output was captured at the actual `output` function breakpoint (format
  pointer in `RCX`, register args), not reconstructed from expected strings. Two
  invalid-PID control runs occurred first: one exposed an empty-read bug in the
  tracer's format-string reader, which was fixed (`ida_idd.dbg_read_memory`), and
  the second verified real format strings and `%lu=87`. Only then was the Roblox
  PID used. Breakpoint installation and hit counts (`6` installed, `20` hits) are
  logged in the JSONL.
- The `sizeGateJb @ 0x0` mismatch is reported as observed: the second patch-check
  target equals the EXE base (`0x7FF60E2E0000`). It is not silently "corrected".
- The pairing result is limited to what the injector printed. In
  `sub_140014580`, both a 5 s wait timeout and a wrong 14-byte token produce the
  same `FROSTWL mismatch` line; the trace did not record the remote thread's exit
  code, so timeout versus wrong token is not claimed.
- Roblox PID 9080's disappearance is recorded as a temporal correlation: the
  player log's last line is 2.44 s after the module-loaded hit and 2.60 s before
  the pairing-mismatch print; Crashpad logged session end 8.5 s later with no
  minidump, and no WER Application Error was found. No faulting module or
  exception code is claimed for PID 9080.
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

1. **Pairing failure / incomplete injection.** The live injector run reached
   `Frost-Module.dll loaded at 0x7FFFEC4E0000` but failed `FROSTWL` pairing and
   printed `[!] injection failed`; `[*] done` was never reached. The root cause of
   the pairing mismatch (wrong/unpaired module build, or Roblox exiting during the
   5 s attestation wait) is unresolved. A repeat would instrument
   `sub_140014580` (or capture the remote thread exit code) and preserve a fresh
   Roblox PID for a post-pairing probe.
2. **Roblox exit during/after Frost-Module load.** PID 9080's player log ends at
   22:42:52.503 local and Crashpad saw session end at 22:43:03.638 with no
   minidump; no WER Application Error was recorded. The faulting module and
   exception code remain unknown, as for PID 10016 and PID 1120. The helper-path
   `CloneGuard` message explains PID 10016 at the application level only.
3. **Frost.exe MCP server (not tested).** The Tauri app was not launched in this
   pass, so its `--mcp` stdio behavior remains static-only evidence. With the
   elevated/Defender-off setup it can now be run in a bounded session if needed.
4. **Thread-start attribution.** `NtQueryInformationThread(ThreadQuerySetWin32StartAddress)`
   returned `0xC0000022` for all 74 Roblox threads in the earlier non-admin PID
   1468 pass; it was not retried in the elevated PID 9080 pass. The IAT resolution
   and module's own log remain the positive evidence; absence of thread-start hits
   is not claimed.
5. **Deeper IPC/network and MCP correlation.** No live module-pipe protocol capture
   was made: PID 1468 had no injected module, and PID 9080's injector failed
   pairing before a pipe was observed. MCP tool traffic was not captured.

## Reproduction notes

- Froststrap join command (existing install, no reinstall):
  `froststrap.exe --player --roblox-version version-c1f9d027352b4852 --game-shortcut 123974602339071`
- Recover/stage the injector for a trace without downloading Roblox:
  `python recover_injector.py` (writes `recovered/build.zip`), extract
  `FrostInj.exe` plus `Frost-Module.dll` into `re\dyn\hostrun\staged\`, then
  deploy the replacement `RobloxPlayerBeta.dll` and launch the join command.
- Live injector trace (elevated, after PID exists; script dir =
  `re\dyn\hostrun\scripts`):
  `set FROST_TARGET_PID=9080`, `set FROST_INJ_EXE=...\re\dyn\hostrun\staged\FrostInj.exe`,
  `idat.exe -A -S"ida_injector_trace.py" -L"...\logs\ida_injector_trace_9080_ida.log" "...\ida\FrostInj_static.i64"`
  (copy `re\ida\FrostInj.exe.i64` to `FrostInj_static.i64` first; the tracer uses
  `live_base + RVA`, not static addresses).
- Outputs for the live run: `logs\ida_injector_trace_9080.jsonl`,
  `logs\ida_injector_trace_9080_summary.json`,
  `logs\ida_injector_trace_9080_ida.log`; control runs:
  `logs\ida_injector_trace_999998.jsonl` (post-fix) and 999999 (pre-fix).
- Hidden-DLL map and import probes:
  `python memmap_probe.py 1468 memmap_preinject_1468.json` and
  `python psapi_iat_probe.py 1468 psapi_iat_1468.json` (and PID 9080 equivalents
  `memmap_preinject_9080.json`, `psapi_iat_9080.json`).
- IDA probe (works without touching Roblox):
  `idat.exe -A -S"ida_probe_debug.py" -L"ida_probe_debug_ida.log" FrostInj.exe.i64`
- Decompiler live check:
  `python decompiler_live_probe.py` and `decompiler_routes_probe.py`
- All runtime logs, scripts, databases and restore copies for this pass live under
  `%LOCALAPPDATA%\Frost\re\dyn\hostrun\`. They are not committed to this repository.
- The deployed replacement DLL was restored from `.frost-orig` after the target
  process was closed; the post-restore SHA-256 matches the backed-up original.
  Staged copies of `FrostInj.exe` and `Frost-Module.dll` were removed.

Nothing in this repository is affiliated with Frost or Roblox. It exists for
detection, analysis and removal of the software described here.
