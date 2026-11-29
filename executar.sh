#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

if [[ $# -gt 1 ]]; then
    printf 'Uso: %s [arquivo.lp]\n' "${0##*/}" >&2
    exit 64
fi

ARQUIVO="${1:-tests/1.lp}"

if [[ ! -f "$ARQUIVO" ]]; then
    printf 'Erro: arquivo nao encontrado: %s\n' "$ARQUIVO" >&2
    exit 66
fi

if ! command -v gcc >/dev/null 2>&1; then
    printf 'Erro: GCC nao encontrado no sistema.\n' >&2
    exit 127
fi

make
./compilador_p -r "$ARQUIVO"

printf '\nExecucao solicitada concluida.\n'