@echo off
cd /d "%~dp0"
set "SFML_INSTALL=C:\Program Files\SFML-2.6.2"
set "PATH=%SFML_INSTALL%\mingw64\bin;%SFML_INSTALL%\SFML-2.6.2\bin;%PATH%"

if not exist "build\app.exe" (
    echo Executable introuvable : build\app.exe. Compilez d'abord le projet avec make all.
    pause
    exit /b 1
)

start "Jeu de la vie" cmd /c "chcp 65001 >nul & build\app.exe %* || pause"
