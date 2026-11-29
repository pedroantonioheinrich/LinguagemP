#!/usr/bin/env bash
set -Eeuo pipefail

VERMELHO='\033[0;31m'
VERDE='\033[0;32m'
NC='\033[0m'

printf '%bRemovendo a Linguagem P...%b\n' "$VERMELHO" "$NC"

if [[ -f /usr/local/bin/lp ]]; then
    if command -v sudo >/dev/null 2>&1; then
        sudo rm -f /usr/local/bin/lp
    else
        rm -f /usr/local/bin/lp
    fi
else
    printf 'O comando lp nao esta instalado em /usr/local/bin.\n'
fi

DOC_DIR="$HOME/.linguagemp"
if [[ -d "$DOC_DIR" ]]; then
    rm -rf "$DOC_DIR"
fi

for rc_file in "$HOME/.bashrc" "$HOME/.zshrc"; do
    if [[ -f "$rc_file" ]]; then
        sed -i '/alias lp-ajuda=/d' "$rc_file"
    fi
done

printf '%bDesinstalacao concluida.%b\n' "$VERDE" "$NC"