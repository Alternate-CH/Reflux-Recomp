# Unreal Engine 5 — Android BYOA Setup

## 1. Install Unreal Engine 5 & Android SDK
1. Install **Unreal Engine 5.4** (or 5.3/5.5) via the Epic Games Launcher (enable **Android** target support in Options).
2. Install **Android Studio** and run UE5's `Engine/Extras/Android/SetupAndroid.bat` so NDK, SDK, and JDK paths are configured automatically.

## 2. Open & Build the Project
1. Unzip this scaffold into a clean folder (or a `ue5/` branch of your repo).
2. Right-click `RefluxRecomp.uproject` → **Generate Visual Studio project files** (or double-click it to let UE5 compile the `RefluxRecomp` C++ module).
3. In the Editor, create a startup Widget/GameMode that reads `RefluxByoaSubsystem -> IsByoaVerified()` and shows `GetByoaErrorMessage()` if false.

## 3. Package & Test on Android
1. Go to **Platforms → Android → Package Project** to build the APK.
2. Install via `adb install -r` (or UE5's `Install_*.bat`).
3. Push your `extracted/manifest.json` and extracted assets to `/sdcard/Android/data/com.refluxrecomp.byoa/files/extracted/`.
