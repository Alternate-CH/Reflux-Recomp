# Godot 4 BYOA Setup (Android, No Boot Splash)

- **Boot splash disabled:** `project.godot` sets `boot_splash/show_image=false`, so the app opens straight into your own scene with zero Godot logo.
- **Zero C:\ bloat:** You can either let GitHub Actions (`.github/workflows/android-godot.yml`) build `RefluxRecomp-debug.apk` automatically on every push, or run the ~100 MB Godot 4.3 editor directly from `D:\`.

## Testing on Android
1. Download `RefluxRecomp-godot4-android-debug` from GitHub Actions and install `RefluxRecomp-debug.apk`:
   ```powershell
   .\adb.exe install -r "$env:USERPROFILE\Downloads\RefluxRecomp-debug.apk"
   ```
2. Push `manifest.json` and any `.png` (e.g. from `_Bonus\DigitalArtbook\Illust\`) as `test.png`:
   ```powershell
   '{}' | Set-Content -Encoding utf8 "$env:TEMP\manifest.json"
   .\adb.exe shell mkdir -p /sdcard/Android/data/com.refluxrecomp.byoa/files/extracted
   .\adb.exe push "$env:TEMP\manifest.json" /sdcard/Android/data/com.refluxrecomp.byoa/files/extracted/manifest.json
   .\adb.exe push "D:\Drunkgame\Drunken Goddess Reflux\_Bonus\DigitalArtbook\Illust\Other\Still_CounterFam.png" /sdcard/Android/data/com.refluxrecomp.byoa/files/extracted/test.png
   ```
