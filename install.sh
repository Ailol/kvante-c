#!/bin/sh
mkdir -p ~/.local/bin&&cp "${0%/*}/kvante" ~/.local/bin/&&chmod 755 ~/.local/bin/kvante
for f in ~/.profile ~/.bashrc ~/.zshrc;do grep -qs local/bin "$f" 2>/dev/null||echo 'export PATH="$HOME/.local/bin:$PATH"'>>"$f";done
