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



rem Strip surrounding quotes if present

set "GAME_DIR=%GAME_DIR:"=%"



if not exist "%GAME_DIR%" (

    echo [ERROR] Folder not found: "%GAME_DIR%"

    pause

    exit /b 1

)



python "%~dp0build_byoa_zip.py" --game-dir "%GAME_DIR%" --output "%~dp0..\byoa_assets.zip"

if errorlevel 1 (

    echo.

    echo Conversion failed. Check the message above.

    pause

    exit /b 1

)



echo.

echo Done! Copy byoa_assets.zip to your phone's Downloads folder

echo and tap "Import BYOA Zip" inside Reflux-Recomp.

pause

