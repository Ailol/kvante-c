@echo off
setlocal DisableDelayedExpansion
if "%~1"=="" goto fabrik
if "%~1"=="-" goto infer
if "%~1"=="~" goto infer
if not defined USERPROFILE exit /b 2
if /i "%~1"=="%USERPROFILE%" goto infer
exit /b 2
:infer
if not "%~4"=="" exit /b 2
if "%~2"=="" (
  if not "%~3"=="" exit /b 2
  "%~dp0wave.exe" "~"
) else if "%~3"=="" (
  "%~dp0wave.exe" "~" "%~2"
) else (
  "%~dp0wave.exe" "~" "%~2" "%~3"
)
exit /b %errorlevel%
:fabrik
python "%~dp0fabrik\c\fb\canvas.py" --engine "%~dp0kvante.exe"
exit /b %errorlevel%
