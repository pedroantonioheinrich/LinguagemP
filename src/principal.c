#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sintatico.h"

#define LP_EXIT_OK 0
#define LP_EXIT_ERROR 1
#define LP_EXIT_USAGE 64
#define LP_EXIT_SOURCE 66
#define LP_VERSION "1.0.0"

void mostrar_ajuda(void) {
    printf("================================================\n");
    printf("           LINGUAGEM P - COMPILADOR             \n");
    printf("================================================\n");
    printf("Uso:\n");
    printf("  lp -h                        Mostrar ajuda\n");
    printf("  lp version                   Mostrar versao\n");
    printf("  lp check <arquivo.lp>        Traduzir e validar o C gerado\n");
    printf("  lp build <arquivo.lp>        Traduzir e compilar o programa\n");
    printf("  lp run <arquivo.lp>          Traduzir, compilar e executar\n");
    printf("  lp -c <arquivo.lp>           Traduzir para codigo_gerado.c\n");
    printf("  lp -r <arquivo.lp>           Traduzir, compilar e executar\n");
    printf("================================================\n");
}

static int traduzir(const char* arquivo_entrada) {
    FILE* fonte = fopen(arquivo_entrada, "r");
    if (!fonte) {
        fprintf(stderr, "lp: nao foi possivel abrir '%s'\n", arquivo_entrada);
        return LP_EXIT_SOURCE;
    }
    sintatico_definir_fonte(arquivo_entrada);
    int erros = analisar(fonte);
    fclose(fonte);
    if (erros != 0) {
        remove("codigo_gerado.c");
        return LP_EXIT_ERROR;
    }
    return LP_EXIT_OK;
}

static int arquivo_existe(const char* caminho) {
    FILE* arquivo = fopen(caminho, "rb");
    if (!arquivo) return 0;
    fclose(arquivo);
    return 1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        mostrar_ajuda();
        return LP_EXIT_USAGE;
    }

    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        mostrar_ajuda();
        return LP_EXIT_OK;
    }

    if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0 ||
        strcmp(argv[1], "version") == 0) {
        printf("Linguagem P %s\n", LP_VERSION);
        return LP_EXIT_OK;
    }

    if (strcmp(argv[1], "check") == 0) {
        if (argc != 3) {
            fprintf(stderr, "Uso: lp check <arquivo.lp>\n");
            return LP_EXIT_USAGE;
        }
        if (traduzir(argv[2]) != LP_EXIT_OK) return LP_EXIT_SOURCE;
        if (!arquivo_existe("codigo_gerado.c")) return LP_EXIT_ERROR;
        return system("gcc -Wall -Wextra -Iinclude -fsyntax-only codigo_gerado.c") == 0
            ? LP_EXIT_OK : LP_EXIT_ERROR;
    }

    if (strcmp(argv[1], "build") == 0) {
        if (argc != 3) {
            fprintf(stderr, "Uso: lp build <arquivo.lp>\n");
            return LP_EXIT_USAGE;
        }
        if (traduzir(argv[2]) != LP_EXIT_OK) return LP_EXIT_SOURCE;
        return system("gcc -Wall -Wextra -Iinclude codigo_gerado.c src/biblioteca_padrao.c -o programa") == 0
            ? LP_EXIT_OK : LP_EXIT_ERROR;
    }

    if (strcmp(argv[1], "run") == 0) {
        if (argc != 3) {
            fprintf(stderr, "Uso: lp run <arquivo.lp>\n");
            return LP_EXIT_USAGE;
        }
        if (traduzir(argv[2]) != LP_EXIT_OK) return LP_EXIT_SOURCE;
        if (system("gcc -Wall -Wextra -Iinclude codigo_gerado.c src/biblioteca_padrao.c -o programa") != 0)
            return LP_EXIT_ERROR;
        return system("./programa") == 0 ? LP_EXIT_OK : LP_EXIT_ERROR;
    }

    if (strcmp(argv[1], "-c") == 0 || strcmp(argv[1], "-r") == 0) {
        if (argc != 3) {
            fprintf(stderr, "Uso: lp %s <arquivo.lp>\n", argv[1]);
            return LP_EXIT_USAGE;
        }
        if (traduzir(argv[2]) != LP_EXIT_OK) return LP_EXIT_SOURCE;
        if (strcmp(argv[1], "-r") == 0) {
            if (system("gcc -Wall -Wextra -Iinclude codigo_gerado.c src/biblioteca_padrao.c -o temp_exec") != 0)
                return LP_EXIT_ERROR;
            int status = system("./temp_exec");
            system("rm -f temp_exec codigo_gerado.c");
            return status == 0 ? LP_EXIT_OK : LP_EXIT_ERROR;
        }
        printf("Sucesso! codigo_gerado.c foi criado.\n");
        return LP_EXIT_OK;
    }

    fprintf(stderr, "lp: comando desconhecido '%s'\n", argv[1]);
    mostrar_ajuda();
    return LP_EXIT_USAGE;
}