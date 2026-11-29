#!/usr/bin/env bash
set -Eeuo pipefail

REPO_URL="https://raw.githubusercontent.com/pedroantonioheinrich/LinguagemP/main"
TEMP_DIR="$(mktemp -d "${TMPDIR:-/tmp}/linguagemp-install.XXXXXX")"
trap 'rm -rf "$TEMP_DIR"' EXIT

if ! command -v gcc >/dev/null 2>&1; then
    printf 'Erro: GCC nao encontrado. Instale o build-essential ou o GCC do seu sistema.\n' >&2
    exit 127
fi

if ! command -v curl >/dev/null 2>&1; then
    printf 'Erro: curl nao encontrado.\n' >&2
    exit 127
fi

arquivos_c=(
    principal.c lexico.c sintatico.c semantico.c gerador.c logs.c
    formatador_c.c tradutor_string.c tradutor_expressao.c
    tradutor_variavel.c tradutor_fluxo.c tradutor_registro.c
    tradutor_funcao.c
)

arquivos_h=(
    lexico.h sintatico.h semantico.h gerador.h tradutores.h logs.h
)

mkdir -p "$TEMP_DIR/src" "$TEMP_DIR/include"
printf 'Baixando Linguagem P do repositorio oficial...\n'

for arquivo in "${arquivos_c[@]}"; do
    printf '  -> src/%s\n' "$arquivo"
    curl --fail --silent --show-error --location \
        "$REPO_URL/src/$arquivo" -o "$TEMP_DIR/src/$arquivo"
done

for arquivo in "${arquivos_h[@]}"; do
    printf '  -> include/%s\n' "$arquivo"
    curl --fail --silent --show-error --location \
        "$REPO_URL/include/$arquivo" -o "$TEMP_DIR/include/$arquivo"
done

printf 'Compilando binario...\n'
(
    cd "$TEMP_DIR"
    gcc -Wall -Wextra -Iinclude -c src/*.c
    gcc -o lp *.o
)

printf 'Configurando comando global lp...\n'
if command -v sudo >/dev/null 2>&1; then
    sudo install -m 0755 "$TEMP_DIR/lp" /usr/local/bin/lp
else
    install -m 0755 "$TEMP_DIR/lp" /usr/local/bin/lp
fi

DOC_DIR="$HOME/.linguagemp"
mkdir -p "$DOC_DIR"
curl --fail --silent --show-error --location \
    "$REPO_URL/INSTRUCOES.md" -o "$DOC_DIR/INSTRUCOES.md"
curl --fail --silent --show-error --location \
    "$REPO_URL/FOLHA_DE_DICAS.md" -o "$DOC_DIR/FOLHA_DE_DICAS.md"

for rc_file in "$HOME/.bashrc" "$HOME/.zshrc"; do
    if [[ -f "$rc_file" ]]; then
        sed -i '/alias lp-ajuda=/d' "$rc_file"
        printf '\nalias lp-ajuda='"'"'cat %s/INSTRUCOES.md'"'"'\n' "$DOC_DIR" >> "$rc_file"
    fi
done

printf 'Linguagem P instalada com sucesso.\n'
printf 'Teste com: lp -h\n'
printf 'Abra o guia com: lp-ajuda\n'