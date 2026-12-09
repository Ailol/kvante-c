: << 'CMDBLOCK'
@echo off
set "D=%~dp0"
set "BIN=%USERPROFILE%\.local\bin"
if not exist "%BIN%" mkdir "%BIN%"
certutil -f -decodehex "%D%install.hex" "%BIN%\kvante.exe" >nul
powershell -NoProfile -Command "$p=[Environment]::GetEnvironmentVariable('Path','User');if($p -notlike '*%BIN%*'){[Environment]::SetEnvironmentVariable('Path',($p+';%BIN%').Trim(';'),'User')}"
if "%~1"=="" ("%BIN%\kvante.exe" "%D%showcase.c") else ("%BIN%\kvante.exe" "%~1")
exit /b
CMDBLOCK
set -e
D="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$HOME/.local/bin"
cp "$D/kvante" "$HOME/.local/bin/kvante" && chmod 755 "$HOME/.local/bin/kvante"
for f in "$HOME/.profile" "$HOME/.bashrc" "$HOME/.zshrc"; do
  grep -qs 'local/bin' "$f" 2>/dev/null || printf '\nexport PATH="$HOME/.local/bin:$PATH"\n' >> "$f"
done
"$HOME/.local/bin/kvante" "${1:-$D/showcase.c}"
