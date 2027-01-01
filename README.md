# Rooftops & Alleys: The Parkour Game - Android port (PC version, work in progress)

Android port made by **Shadow Xavier** (https://volvisionmods.com).

This is the code that lets the Windows (Steam) build of Rooftops & Alleys: The Parkour Game (Unreal Engine 5, Direct3D 11) run
on ARM64 Android. It is built on the GALVAN Android port: an on-device x86-64 to ARM64 translator (`jit/`), a Win64 runtime in
C (`runtime/`), DXVK-Native for Direct3D 11 on Vulkan (`gfx/`) and the app with its launcher and touch controls (`android/`).

- **There is no game in here.** Bring your own PC copy of the game (the folder with `RooftopsandAlleys` and `Engine` in it).
  This port is not made or endorsed by the game's makers.
- **Download:** "Test build" pre-releases under Releases are for testing. Full releases come later.
- The earlier Switch (nx2android) notes are kept in the branch `switch-nx2android`.

## License
GNU GPL v3 with a credit rule, see `LICENSE` and `NOTICE`. In short: you may use and change this code, but you must keep the
credit "Android port made by Shadow Xavier", say what you changed, and publish the source of your version under the same license.
Parts from other projects keep their own licenses (`NOTICE`, `THIRD_PARTY_NOTICES.md`).

## Build
`./build.sh --lazy` (Docker) makes `out/RooftopsAndroid-Lazy-<version>.apk`. `tools/jit_test/run.sh` tests the translator.
