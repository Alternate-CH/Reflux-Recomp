# Building Reflux-Recomp (Android / Linux / NX)

## 1. Android (Test First)
1. Clone SDL2 (`release-2.30.x`) and copy its `android-project/` template into a local `android/` folder.
2. In `android/app/jni/CMakeLists.txt`, add this repo as a subdirectory or point `externalNativeBuild.cmake.path` in `android/app/build.gradle` to `CMakeLists.txt`.
3. Provide prebuilt Android ARM64 (`arm64-v8a`) FFmpeg libraries (`libavformat`, `libavcodec`, `libavutil`, `libswscale`) and pass `-DFFMPEG_ROOT=/path/to/ffmpeg-android` in `build.gradle`'s `cmake.arguments`.
4. Build and install via Gradle / ADB:
   ```bash
   ./gradlew assembleDebug
   adb install -r app/build/outputs/apk/debug/app-debug.apk
   ```
5. Push your BYOA test folder to the app's external storage path so the BYOA gate passes:
   ```bash
   adb shell mkdir -p /sdcard/Android/data/org.libsdl.app/files/extracted
   adb push manifest.json /sdcard/Android/data/org.libsdl.app/files/extracted/
   adb push test.gif /sdcard/Android/data/org.libsdl.app/files/extracted/
   ```
   (Replace `org.libsdl.app` with your `applicationId` in `build.gradle`.)

## 2. Linux
Install SDL2 and FFmpeg dev packages (`libsdl2-dev libavformat-dev libavcodec-dev libavutil-dev libswscale-dev`), then:
```bash
cmake -B build-linux -DCMAKE_BUILD_TYPE=Release
cmake --build build-linux -j
```

## 3. Nintendo Switch (NX via devkitPro)
Install `devkitA64`, `libnx`, `switch-sdl2`, and `switch-ffmpeg` via `dkp-pacman`, then:
```bash
cmake -B build-nx -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/switch.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-nx -j
elf2nro build-nx/RefluxRecomp build-nx/RefluxRecomp.nro
```
Copy `RefluxRecomp.nro` and your `extracted/` folder to `sdmc:/switch/Reflux-Recomp/`.
