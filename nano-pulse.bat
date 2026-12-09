: << 'CMDBLOCK'
@echo off
setlocal DisableDelayedExpansion
set "D=%~dp0"
set "BIN=%USERPROFILE%\.local\bin"
if not exist "%BIN%" mkdir "%BIN%" || exit /b 1
certutil -f -decodehex "%D%install.hex" "%BIN%\kvante.exe" >nul || exit /b 1
copy /Y "%BIN%\kvante.exe" "%BIN%\wave.exe" >nul || exit /b 1
copy /Y "%D%infer.cmd" "%BIN%\infer.cmd" >nul || exit /b 1
set "FB=%BIN%\fabrik"
if not exist "%FB%\c\fb" mkdir "%FB%\c\fb" || exit /b 1
if not exist "%FB%\c\elektromagnetik" mkdir "%FB%\c\elektromagnetik" || exit /b 1
if not exist "%FB%\.ntml" mkdir "%FB%\.ntml" || exit /b 1
for %%F in (fb.py canvas.py) do copy /Y "%D%c\fb\%%F" "%FB%\c\fb\%%F" >nul || exit /b 1
for %%F in (verify.py projection.py jam.hex) do copy /Y "%D%c\elektromagnetik\%%F" "%FB%\c\elektromagnetik\%%F" >nul || exit /b 1
for %%F in (np.nml fabrik.ntml) do copy /Y "%D%.ntml\%%F" "%FB%\.ntml\%%F" >nul || exit /b 1
powershell -NoProfile -Command "$b=$env:BIN;$p=[Environment]::GetEnvironmentVariable('Path','User');if(($p -split ';') -notcontains $b){[Environment]::SetEnvironmentVariable('Path',($p+';'+$b).Trim(';'),'User')}" || exit /b 1
if "%~1"=="" (
  "%BIN%\kvante.exe" - "%D%sample.kv" || exit /b 1
  call "%BIN%\infer.cmd" - "%D%sample.kv"
) else (
  "%BIN%\kvante.exe" %*
)
exit /b %errorlevel%
CMDBLOCK
set -eu
case "$(uname -s):$(uname -m)" in
  Linux:x86_64) ;;
  *) printf '%s\n' 'Unsupported native target: Linux x86-64 or Windows x64 required.' >&2; exit 1;;
esac
D="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
BIN="$HOME/.local/bin"
mkdir -p "$BIN"
cp "$D/kvante" "$BIN/kvante"
cp "$BIN/kvante" "$BIN/wave"
cp "$D/infer" "$BIN/infer"
FB="$BIN/fabrik"
mkdir -p "$FB/c/fb" "$FB/c/elektromagnetik" "$FB/.ntml"
cp "$D/c/fb/fb.py" "$D/c/fb/canvas.py" "$FB/c/fb/"
cp "$D/c/elektromagnetik/verify.py" "$D/c/elektromagnetik/projection.py" "$D/c/elektromagnetik/jam.hex" "$FB/c/elektromagnetik/"
cp "$D/.ntml/np.nml" "$D/.ntml/fabrik.ntml" "$FB/.ntml/"
chmod 755 "$BIN/kvante" "$BIN/wave" "$BIN/infer"
for f in "$HOME/.profile" "$HOME/.bashrc" "$HOME/.zshrc"; do
  grep -Fqs 'export PATH="$HOME/.local/bin:$PATH"' "$f" || printf '\nexport PATH="$HOME/.local/bin:$PATH"\n' >> "$f"
done
if [ "$#" -eq 0 ]; then
  "$BIN/kvante" - "$D/sample.kv"
  exec "$BIN/infer" - "$D/sample.kv"
fi
exec "$BIN/kvante" "$@"
