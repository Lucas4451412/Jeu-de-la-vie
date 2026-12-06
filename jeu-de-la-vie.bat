@echo off
cd /d "%~dp0"

if not exist "build\app.exe" (
    echo Executable introuvable : build\app.exe.
    echo Si vous utilisez les sources, compilez d'abord le projet avec : make all
    pause
    exit /b 1
)

start "Jeu de la vie" cmd /c "chcp 65001 >nul & build\app.exe %* || pause"
