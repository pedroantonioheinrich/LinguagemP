#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

make >/dev/null

positive=0
negative=0
failures=0

is_negative() {
    case "$1" in
        5.lp|38.lp|55.lp) return 0 ;;
        *) return 1 ;;
    esac
}

rm -rf tests/gerados
mkdir -p tests/gerados

for source in tests/*.lp; do
    base="$(basename "$source" .lp)"

    if is_negative "$(basename "$source")"; then
        if ./compilador_p check "$source" >/dev/null 2>&1; then
            printf 'NEGATIVO INESPERADO: %s compilou\n' "$source"
            failures=$((failures + 1))
        else
            printf 'NEGATIVO OK: %s\n' "$source"
            negative=$((negative + 1))
        fi
        continue
    fi

    if ./compilador_p check "$source" >/dev/null 2>&1; then
        cp codigo_gerado.c "tests/gerados/$base.c"
        printf 'POSITIVO OK: %s\n' "$source"
        positive=$((positive + 1))
    else
        printf 'POSITIVO FALHOU: %s\n' "$source"
        failures=$((failures + 1))
    fi
done

rm -f codigo_gerado.c

printf '\nPositivos: %d\nNegativos: %d\nFalhas: %d\n' "$positive" "$negative" "$failures"

if [[ "$failures" -ne 0 ]]; then
    exit 1
fi
