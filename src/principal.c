#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sintatico.h"
#include "semantico.h"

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
    printf("\nOpcoes de diagnostico:\n");
    printf("  --verbose                    Mostrar contexto de escopo/funcao nos erros\n");
    printf("  --quiet                      Suprimir mensagens de diagnostico\n");
    printf("  --color                      Colorir mensagens de erro\n");
    printf("\nCodigos de saida: 0=ok, 1=erro de traducao/semantica, 64=uso invalido, 66=fonte inacessivel\n");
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

/** Converte o resultado de traduzir() no codigo de saida especificado. */
static int codigo_saida(int resultado) {
    return resultado == LP_EXIT_SOURCE ? LP_EXIT_SOURCE : LP_EXIT_ERROR;
}

static int arquivo_existe(const char* caminho) {
    FILE* arquivo = fopen(caminho, "rb");
    if (!arquivo) return 0;
    fclose(arquivo);
    return 1;
}

int main(int argc, char* argv[]) {
    int verbose = 0, quiet = 0, color = 0;
    const char* comando = NULL;
    const char* arquivo = NULL;
    int extras = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--verbose") == 0) { verbose = 1; continue; }
        if (strcmp(argv[i], "--quiet") == 0) { quiet = 1; continue; }
        if (strcmp(argv[i], "--color") == 0) { color = 1; continue; }
        if (!comando) comando = argv[i];
        else if (!arquivo) arquivo = argv[i];
        else extras++;
    }

    semantico_diagnosticos_verbose(verbose);
    semantico_diagnosticos_quiet(quiet);
    semantico_diagnosticos_cor(color);

    if (!comando) {
        mostrar_ajuda();
        return LP_EXIT_USAGE;
    }

    if (strcmp(comando, "-h") == 0 || strcmp(comando, "--help") == 0) {
        mostrar_ajuda();
        return LP_EXIT_OK;
    }

    if (strcmp(comando, "-v") == 0 || strcmp(comando, "--version") == 0 ||
        strcmp(comando, "version") == 0) {
        printf("Linguagem P %s\n", LP_VERSION);
        return LP_EXIT_OK;
    }

    if (strcmp(comando, "check") == 0 || strcmp(comando, "build") == 0 ||
        strcmp(comando, "run") == 0 || strcmp(comando, "-c") == 0 || strcmp(comando, "-r") == 0) {
        if (!arquivo || extras > 0) {
            fprintf(stderr, "Uso: lp %s <arquivo.lp>\n", comando);
            return LP_EXIT_USAGE;
        }
        int res = traduzir(arquivo);
        if (res != LP_EXIT_OK) return codigo_saida(res);

        if (strcmp(comando, "check") == 0) {
            if (!arquivo_existe("codigo_gerado.c")) return LP_EXIT_ERROR;
            return system("gcc -Wall -Wextra -Iinclude -fsyntax-only codigo_gerado.c") == 0
                ? LP_EXIT_OK : LP_EXIT_ERROR;
        }
        if (strcmp(comando, "-c") == 0) {
            printf("Sucesso! codigo_gerado.c foi criado.\n");
            return LP_EXIT_OK;
        }

        const char* binario = strcmp(comando, "-r") == 0 ? "temp_exec" : "programa";
        char cmd[512];
        snprintf(cmd, sizeof(cmd),
                 "gcc -Wall -Wextra -Iinclude codigo_gerado.c src/biblioteca_padrao.c src/lp_gc.c src/servicos.c -lm -o %s",
                 binario);
        if (system(cmd) != 0) return LP_EXIT_ERROR;

        if (strcmp(comando, "build") == 0) return LP_EXIT_OK;

        char exec_cmd[256];
        snprintf(exec_cmd, sizeof(exec_cmd), "./%s", binario);
        int status = system(exec_cmd);
        if (strcmp(comando, "-r") == 0) system("rm -f temp_exec codigo_gerado.c");
        return status == 0 ? LP_EXIT_OK : LP_EXIT_ERROR;
    }

    fprintf(stderr, "lp: comando desconhecido '%s'\n", comando);
    mostrar_ajuda();
    return LP_EXIT_USAGE;
}
