@echo off
setlocal
set "gamepath=%~dp0Packaging\20261224-001235-208\Windows"
if not exist "%gamepath%\ProjectLingQi.exe" (
    echo Game package missing. See README.md.
    pause
    exit /b 1
)
start "" /D "%gamepath%" "%gamepath%\ProjectLingQi.exe" -windowed -ResX=1280 -ResY=720
exit /b 0
