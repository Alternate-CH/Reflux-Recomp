@echo off

setlocal

title Reflux-Recomp BYOA Asset Converter



echo ==================================================

echo   Reflux-Recomp - BYOA Asset Packager

echo ==================================================

echo.



if "%~1"=="" (

    set /p "GAME_DIR=Paste or drag your 'Drunken Goddess Reflux' folder here: "

) else (

    set "GAME_DIR=%~1"

)

set "GAME_DIR=%GAME_DIR:"=%"



if not exist "%GAME_DIR%" (

    echo [ERROR] Folder not found: "%GAME_DIR%"

    pause

    exit /b 1

)



echo.

set "DEFAULT_OUT=%~dp0.."

set /p "OUT_DIR=Output folder for byoa_assets.zip (press Enter for %DEFAULT_OUT%): "

if "%OUT_DIR%"=="" set "OUT_DIR=%DEFAULT_OUT%"

set "OUT_DIR=%OUT_DIR:"=%"



if not exist "%OUT_DIR%" mkdir "%OUT_DIR%"



python "%~dp0Build_BYOA_ZIP.py" --game-dir "%GAME_DIR%" --output "%OUT_DIR%\byoa_assets.zip"

if errorlevel 1 (

    echo.

    echo Conversion failed. Check the message above.

    pause

    exit /b 1

)



echo.

echo Done! Saved to: "%OUT_DIR%\byoa_assets.zip"

echo Copy it to your phone and tap "Import BYOA Zip" inside Reflux-Recomp.

pause

