: << 'CMDBLOCK'
@echo off
call "%~dp0nano-pulse.bat" %*
exit /b %errorlevel%
CMDBLOCK
exec sh "$(dirname "$0")/nano-pulse.bat" "$@"
