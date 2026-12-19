<h1 align="center">SekiroiOS</h1>

<p align="center"><strong>Sekiro: Shadows Die Twice (Windows) statically recompiled to native ARM64 for iPhone and iPad.</strong></p>

<p align="center">
  <a href="https://discord.gg/Y5zKSrMETU">Discord</a> ·
  <a href="docs/BUILDING.md">Build guide</a> ·
  <a href="docs/PORTING-NOTES.md">Porting notes</a> ·
  <a href="#credits">Credits</a> ·
  <a href="https://github.com/ibuhs/NativeiOSPorts">More Native iOS Ports</a>
</p>

The game's x86-64 code is translated to C and compiled for ARM64 ahead of time: no emulator and no JIT. DirectX 11 runs through DXVK and Mesa's KosmicKrisp on Metal.

> [!NOTE]
> **The original port is [Sekiro-Recomp](https://github.com/toannguyen05/Sekiro-Recomp) by [toannguyen05](https://github.com/toannguyen05)**, built on [NightSightProductions'](https://github.com/NightSightProductions) Recomp-Framework. Their commits are at the start of this repository's history. This repository adds the changes [listed below](#what-this-version-adds).

> [!IMPORTANT]
> **Bring your own copy of the game.** This unofficial project has source and build tools only. The app you build contains code translated from your copy: don't share the app, `gen*/`, the unpacked exe or game files.

## Status

Playable, and still being worked on. Measured on an iPhone Duo at 720p with low settings:

| | |
| --- | --- |
| Menus | 60 FPS |
| Gameplay | mostly 27–40 FPS |
| Stutter | Background compiling cut freezes over 0.25 s from 20 of 59 five-second samples to 5 of 54, comparing two play sessions (not the same route) |
| Known issues | Some hitches remain when new effects first appear. The phone gets hot in long sessions. Long play and the whole story are untested |

## What this version adds

| Change | What it does |
| --- | --- |
| Background shader compiling | New scene objects no longer stop the game while Metal compiles their shaders. They can appear a moment late the first time |
| Shader cache on disk | Compiled shaders are kept between launches |
| Performance preset | 720p and low settings, applied once. Your original settings are kept and can be restored |
| Performance counter | Frame rate and worst frame, CPU, GPU, memory and heat, in the top left corner |
| Display menu | Stretch to fill, performance preset and performance counter, from the slider button at the top right |
| Controllers | Touch controls and on-screen keys hide while a controller is connected |
| Mac build | Build with Xcode on an Apple silicon Mac. The original Windows build is still in `ios/windows` |

## Getting started

You need an Apple silicon Mac with Xcode, an iPhone or iPad on iOS 26 or later with Developer Mode on, and the Windows Steam version of Sekiro (about 14 GB on the device).

```sh
git clone --recursive https://github.com/ibuhs/SekiroiOS.git
cd SekiroiOS
```

Then follow the **[build guide](docs/BUILDING.md)**. Questions and help: **[Discord](https://discord.gg/Y5zKSrMETU)**.

## How it works

```mermaid
flowchart LR
  subgraph Mac
    A[sekiro.exe, its DLLs, DXVK] --> B[Recomp-Framework] --> C[Generated C] --> D[Clang · ARM64]
  end
  subgraph Device
    D --> E[Game + iOS runtime]
    E --> F[UIKit + GameController]
    E --> G[Direct3D 11 · DXVK] --> H[Vulkan · KosmicKrisp] --> I[Metal]
  end
```

| Source | Role |
| --- | --- |
| [src](src) | Game configuration, Windows and CRT functions |
| [framework](https://github.com/NightSightProductions/Recomp-Framework) | Translator and Windows runtime (submodule) |
| [ios/runtime](ios/runtime) | Startup, display, input, Vulkan loading, performance counter |
| [ios/patches](ios/patches) | Framework and Mesa driver patches |
| [ios/mac](ios/mac) · [ios/windows](ios/windows) | Build tools |

## Credits

- **[toannguyen05](https://github.com/toannguyen05)**: [Sekiro-Recomp](https://github.com/toannguyen05/Sekiro-Recomp), the original Sekiro port this repository is based on.
- **[NightSightProductions](https://github.com/NightSightProductions)**: [Recomp-Framework](https://github.com/NightSightProductions/Recomp-Framework) and [DOOM-Recomp](https://github.com/NightSightProductions/DOOM-Recomp).
- **[yoshisuga](https://github.com/yoshisuga)**: [DOOM-Recomp's iOS port](https://github.com/yoshisuga/DOOM-Recomp/tree/ios-port), which the iOS layer comes from.
- **[DXVK](https://github.com/doitsujin/dxvk)** and Mesa's **[KosmicKrisp](https://docs.mesa3d.org/drivers/kosmickrisp.html)**: the graphics path.
- **[Steamless](https://github.com/atom0s/Steamless)**: unpacking the Steam executable.

Recomp-Framework and DOOM-Recomp are under the MIT license ([notice](third-party/DOOM-Recomp-LICENSE)). The original Sekiro-Recomp doesn't state a license, so its code remains its author's.

Sekiro: Shadows Die Twice and its content belong to FromSoftware and Activision. This project isn't affiliated with them, Valve or Apple.
