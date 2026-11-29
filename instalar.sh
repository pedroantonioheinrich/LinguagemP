#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

VERDE='\033[0;32m'
VERMELHO='\033[0;31m'
AZUL='\033[0;34m'
NC='\033[0m'

info() { printf '%b%s%b\n' "$AZUL" "$1" "$NC"; }
success() { printf '%b%s%b\n' "$VERDE" "$1" "$NC"; }
error() { printf '%b%s%b\n' "$VERMELHO" "$1" "$NC" >&2; }

info "Iniciando instalacao da Linguagem P..."

if ! command -v gcc >/dev/null 2>&1; then
    error "GCC nao encontrado. Instale build-essential no Linux ou o GCC no seu sistema."
    exit 1
fi

if ! command -v make >/dev/null 2>&1; then
    error "Make nao encontrado. Instale a ferramenta make no seu sistema."
    exit 1
fi

info "Compilando projeto..."
make clean
make

if [[ ! -f compilador_p ]]; then
    error "A compilacao nao criou o executavel compilador_p."
    exit 1
fi

info "Configurando comando global 'lp'..."
if command -v sudo >/dev/null 2>&1; then
    sudo install -m 0755 compilador_p /usr/local/bin/lp
else
    install -m 0755 compilador_p /usr/local/bin/lp
fi

DOC_DIR="$HOME/.linguagemp"
mkdir -p "$DOC_DIR"
cp INSTRUCOES.md FOLHA_DE_DICAS.md "$DOC_DIR/"

for rc_file in "$HOME/.bashrc" "$HOME/.zshrc"; do
    if [[ -f "$rc_file" ]]; then
        sed -i '/alias lp-ajuda=/d' "$rc_file"
        printf '\nalias lp-ajuda='"'"'cat %s/INSTRUCOES.md'"'"'\n' "$DOC_DIR" >> "$rc_file"
    fi
done

success "Instalacao concluida!"
printf 'Teste com: %blp -r arquivo.lp%b\n' "$AZUL" "$NC"
printf 'Manual: %blp-ajuda%b\n' "$AZUL" "$NC"