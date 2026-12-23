@echo off
setlocal
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File "%~dp0Tools\LingQi.ps1" Play
if errorlevel 1 (
  echo.
  echo Build or prerequisite check failed. See README.md and Saved\Logs.
  pause
  exit /b 1
)
exit /b 0
