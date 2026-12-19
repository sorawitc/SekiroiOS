# Building on a Mac

You need an Apple silicon Mac with Xcode (iOS 26 SDK or later), Homebrew, and the Windows Steam version of Sekiro. The scripts check that your game files are the version this port was made for. For Windows, see [PORTING-NOTES.md](PORTING-NOTES.md#build-windows-git-bash).

## 1. Get the source

```sh
git clone --recursive https://github.com/ibuhs/SekiroiOS.git
cd SekiroiOS
brew install llvm libclc spirv-llvm-translator spirv-tools spirv-headers bison meson ninja pkg-config xcodegen
```

## 2. Unpack the game's exe

Run [Steamless](https://github.com/atom0s/Steamless) on your `sekiro.exe`. Put the result, `sekiro.exe.unpacked.exe`, in the game folder, or give its path with `UNPACKED_EXE=`.

## 3. Build the graphics driver

```sh
ios/mac/build-driver.sh
```

This downloads Mesa, applies `ios/patches/mesa`, and writes `ios/build/libvulkan_kosmickrisp.dylib`.

## 4. Translate and compile the game

```sh
ios/mac/build-mac.sh /path/to/Sekiro
```

It translates about 237,000 functions, so the first run is long. Later runs only redo what changed. `JOBS=` sets the number of parallel compiles, and `CPU_TARGET=` the device's CPU (default `apple-m3`; `apple-a14` for older devices, also in `ios/app/project.yml`).

## 5. Build the signed app

Use your own team ID and a bundle identifier of your own:

```sh
cd ios/app && xcodegen && cd ../..
xcodebuild -project ios/app/Sekiro.xcodeproj -scheme Sekiro -configuration Release \
  -destination generic/platform=iOS -derivedDataPath ios/build/derived -allowProvisioningUpdates \
  DEVELOPMENT_TEAM=YOURTEAMID PRODUCT_BUNDLE_IDENTIFIER=com.example.sekiro CODE_SIGN_STYLE=Automatic build
```

The app is `ios/build/derived/Build/Products/Release-iphoneos/Sekiro.app`. Install it from Xcode's Devices window, or with `xcrun devicectl device install app --device <UDID> <Sekiro.app>`.

The app has no icon by default. To add one, put an `AppIcon` set in `ios/app/Assets.xcassets` and uncomment the two icon lines in `ios/app/project.yml` before running `xcodegen`.

## 6. Copy the game

With the device connected, open it in Finder, go to **Files**, and copy the whole Sekiro folder into the app, so that it ends up as `Sekiro/sekiro.exe` in the app's documents. Then open the app.

## If something goes wrong

- The log is `Sekiro-recomp.log` in the app's documents. It is rewritten at each launch, so copy it before reopening the app.
- Settings can go in `Sekiro-recomp.env` next to it, one `NAME=VALUE` per line. `RT_ASYNC_PIPELINES=0` turns background shader compiling off.
- Back up your save before reinstalling. Deleting the app deletes it.
- Help: [Discord](https://discord.gg/Y5zKSrMETU).
