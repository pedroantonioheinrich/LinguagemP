#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

make >/dev/null

positive=0
negative=0
executed=0
failures=0

is_negative() {
    case "$1" in
        5.lp|6.lp|38.lp|neg_*.lp) return 0 ;;
        *) return 1 ;;
    esac
}

# Testes que leem dados do stdin nao sao executados automaticamente na suite.
usa_stdin() {
    grep -Eq 'ler\(' "$1"
}

# Arquivos de modulo/biblioteca nao possuem inicio(), logo nao geram main().
tem_inicio() {
    grep -Eq 'inicio[[:space:]]*\(' "$1"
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

        if tem_inicio "$source" && { ! usa_stdin "$source" || [ -f "tests/entradas/$base.in" ]; }; then
            compiled=0
            if gcc -Wall -Wextra -Iinclude "tests/gerados/$base.c" src/biblioteca_padrao.c src/lp_gc.c src/servicos.c \
                -lm -o "tests/gerados/$base.bin" 2>/dev/null; then
                compiled=1
            fi
            entrada="/dev/null"
            if [ -f "tests/entradas/$base.in" ]; then entrada="tests/entradas/$base.in"; fi
            if [[ "$compiled" -eq 1 ]] && \
                timeout 5 "tests/gerados/$base.bin" <"$entrada" >"tests/gerados/$base.out" 2>/dev/null; then
                executed=$((executed + 1))
                if [ -f "tests/saidas/$base.out" ] && \
                   ! diff -q "tests/saidas/$base.out" "tests/gerados/$base.out" >/dev/null; then
                    printf 'SAIDA INCORRETA: %s\n' "$source"
                    diff -u "tests/saidas/$base.out" "tests/gerados/$base.out" | head -10 || true
                    failures=$((failures + 1))
                fi
                rm -f "tests/gerados/$base.bin"
            else
                printf 'EXECUCAO FALHOU: %s\n' "$source"
                failures=$((failures + 1))
            fi
        fi
    else
        printf 'POSITIVO FALHOU: %s\n' "$source"
        failures=$((failures + 1))
    fi
done

# Verificacao dos codigos de saida da CLI
if ./compilador_p check tests/nao_existe.lp >/dev/null 2>&1; then
    printf 'EXIT CODE FALHOU: fonte ausente deveria retornar 66\n'
    failures=$((failures + 1))
else
    rc=$?
    if [[ "$rc" -ne 66 ]]; then
        printf 'EXIT CODE FALHOU: fonte ausente retornou %d (esperado 66)\n' "$rc"
        failures=$((failures + 1))
    fi
fi

if ./compilador_p check tests/6.lp >/dev/null 2>&1; then
    printf 'EXIT CODE FALHOU: erro semantico nao detectado\n'
    failures=$((failures + 1))
else
    rc=$?
    if [[ "$rc" -ne 1 ]]; then
        printf 'EXIT CODE FALHOU: erro semantico retornou %d (esperado 1)\n' "$rc"
        failures=$((failures + 1))
    fi
fi

rm -f codigo_gerado.c

printf '\nPositivos: %d (executados: %d)\nNegativos: %d\nFalhas: %d\n' \
    "$positive" "$executed" "$negative" "$failures"

if [[ "$failures" -ne 0 ]]; then
    exit 1
fi
