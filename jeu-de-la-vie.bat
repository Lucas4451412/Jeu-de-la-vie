@echo off
cd /d "%~dp0"

if not exist "build\app.exe" (
    echo Executable introuvable : build\app.exe.
    echo Si vous utilisez les sources, compilez d'abord le projet avec : make all
    pause
    exit /b 1
)

set "SFML_INSTALL=C:\Program Files\SFML-2.6.2"
set "DEV_PATH=%SFML_INSTALL%\mingw64\bin;%SFML_INSTALL%\SFML-2.6.2\bin"

if exist "build\sfml-graphics-2.dll" goto run_release

start "Jeu de la vie" cmd /c "set PATH=%DEV_PATH%;%PATH% & chcp 65001 >nul & build\app.exe %* || pause"
exit /b 0

:run_release
start "Jeu de la vie" cmd /c "chcp 65001 >nul & build\app.exe %* || pause"
