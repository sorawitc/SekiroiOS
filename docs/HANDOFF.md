# Handoff: building SekiroiOS for an iPad Air M3

Written for the next AI agent or person who continues this work. Read the "Rules" section first.

## Goal

Build `Sekiro.ipa` from this repository and run it on an iPad Air M3 (iOS 26 or later, Developer Mode on).
The project translates the Windows Steam version of Sekiro to ARM64. It contains tools and source only, no game files.
The user has no Mac, so the plan is to build on a GitHub Actions macOS runner and sign the IPA on Windows.

## Rules

- Only a legitimate Windows Steam copy of the game may be used. `ios/mac/build-mac.sh` checks the SHA-256 of
  `sekiro.exe`, `sekiro.exe.unpacked.exe`, the four
  DLLs and DXVK. Do not edit or bypass these checks, and do not adapt the build to other versions or releases.
- The folder `D:\Programs\Sekiro - Shadows Die Twice\` is not usable. Its `sekiro.exe` hash is
  `10f08e80...`, not the Steam one, and it holds `steam_emu.ini`, `steam_api64.cdx` and `sekiro.cdx`, which are
  files of a cracked release. Do not prepare a build input from it and do not help work around this.
- Everything generated from the game (`gen*/`, `ios/build/`, the IPA, the unpacked exe) must stay private.
  Use a private GitHub repository only. Never publish the artifact or a public link to game files.
- Do not paste or commit game files, keys or secrets.

## State (as of this handoff)

| Item | State |
| --- | --- |
| Repo | `d:\Programs\SekiroiOS`, fork-style port of Sekiro-Recomp, build guide in `docs/BUILDING.md` |
| Workflow | `.github/workflows/build-sekiro-ipa.yml` written, never run |
| Old workflow | `.github/workflows/build-ipa.yml` belongs to another project (NxNative, Switch). Not used here. Left unchanged |
| Game input | Not ready. The user needs a Steam copy of the game and the Steamless-unpacked exe |
| Device | iPad Air M3. `CPU_TARGET=apple-m3` (the default) fits |

## What the workflow does

File: `.github/workflows/build-sekiro-ipa.yml`, trigger `workflow_dispatch`, runner `macos-26`, 360 minute limit.

1. Refuses to run if the repository is public.
2. Checks out with submodules and checks for the iPhoneOS SDK 26 or later.
3. `brew install llvm libclc spirv-llvm-translator spirv-tools spirv-headers bison meson ninja pkg-config`.
4. Restores or builds the KosmicKrisp driver with `ios/mac/build-driver.sh` (cached by hash of the script and
   `ios/patches/mesa/**`).
5. Downloads a zip from secret `SEKIRO_FILES_URL` with curl and a cookie jar, accepts it only if it starts with
   `PK\x03\x04`, unzips it, finds `sekiro.exe`, and exports `SEKIRO_GAME_DIR` and `UNPACKED_EXE`.
6. Runs `ios/mac/build-mac.sh "$SEKIRO_GAME_DIR"` with `CPU_TARGET`, `BUNDLE_ID` and `JOBS=$(sysctl -n hw.ncpu)`.
7. Deletes the downloaded files, then uploads `ios/build/Sekiro.ipa` (unsigned) as artifact `Sekiro-unsigned-ipa`, kept 3 days.

The zip must hold exactly these files (any folder layout inside):
`sekiro.exe`, `sekiro.exe.unpacked.exe`, `fmodex64.dll`, `fmod_event64.dll`, `oo2core_6_win64.dll`, `bink2w64.dll`.
The other 14 GB of the game is not needed to build.

## Steps left

1. User: install Sekiro from Steam on Windows. Check `Get-FileHash sekiro.exe` equals the hash in "Rules".
2. User: run Steamless on `sekiro.exe` to get `sekiro.exe.unpacked.exe` in the same folder.
3. Optional helper (not written yet): a PowerShell script that verifies the six files against the hashes in
   `ios/mac/build-mac.sh` and writes the zip.
4. User: upload the zip to private storage. If OneDrive is used, a link that works without sign-in is public, so
   delete the link after the build. A better option is rclone or a private bucket, which needs the workflow's download
   step changed to use credentials from Secrets.
5. User: make the GitHub repository private, add secret `SEKIRO_FILES_URL`, run the workflow.
6. User: download `Sekiro-unsigned-ipa`, sign and install it with iloader (a free Apple ID works, the app expires after 7 days).
7. User: copy the whole game folder (about 14 GB) into the app's `Documents/Sekiro` using Apple Devices, Files tab.
8. Debug with `Sekiro-recomp.log` in the app's Documents, or `bash ios/windows/device-log.sh` (needs pymobiledevice3).

## Known risks and unknowns

- The first translation covers about 237,000 functions. A standard runner (3 to 4 cores) may hit the 6 hour limit.
  Options: a larger runner, caching `gen*/` and `ios/build/` between runs, or lowering the work per job.
- `ios/mac/build-driver.sh` has not been read or run by the author of the workflow. It may need more tools on the runner.
- The `macos-26` image and its Xcode version were not checked. The workflow fails early if the SDK is older than 26.
- Private repositories use macOS minutes at a 10x rate.
- Performance reference from the README is for an iPhone (27 to 40 FPS at 720p, low settings). No M3 numbers exist yet.
- The Windows path (`ios/windows/build-ipa.sh`, TheosWin toolchain) is an alternative. `docs/PORTING-NOTES.md`
  lists no download links for its toolchain, SDK or driver, so it is harder.

## Useful files

- `README.md`, `docs/BUILDING.md` (Mac build), `docs/PORTING-NOTES.md` (Windows build, test, notes)
- `ios/mac/build-mac.sh` (translate, compile, package; contains all hash checks)
- `ios/mac/build-driver.sh` (graphics driver)
- `ios/windows/make_ipa.py` (packs the IPA), `ios/app/project.yml` and `Info.plist` (Xcode app)
- `.github/workflows/build-sekiro-ipa.yml` (CI)
