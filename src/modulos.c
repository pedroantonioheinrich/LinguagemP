#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "modulos.h"

#define MAX_MODULOS 100

static char modulos[MAX_MODULOS][512];
static int qtd_modulos = 0;
static int qtd_erros_modulos = 0;

static int ja_carregado(const char* caminho) {
    for (int i = 0; i < qtd_modulos; i++) {
        if (strcmp(modulos[i], caminho) == 0) return 1;
    }
    return 0;
}

static int existe_arquivo(const char* caminho) {
    struct stat st;
    return stat(caminho, &st) == 0 && S_ISREG(st.st_mode);
}

void modulos_resetar(void) {
    qtd_modulos = 0;
    qtd_erros_modulos = 0;
}

int modulo_resolver(const char* origem, const char* nome_modulo) {
    char caminho[512];

    if (nome_modulo[0] == '/') {
        snprintf(caminho, sizeof(caminho), "%s", nome_modulo);
    } else {
        char base[512] = "";
        const char* barra = strrchr(origem, '/');
        if (barra) {
            size_t tamanho = (size_t)(barra - origem + 1);
            if (tamanho >= sizeof(base)) tamanho = sizeof(base) - 1;
            memcpy(base, origem, tamanho);
            base[tamanho] = '\0';
        }
        snprintf(caminho, sizeof(caminho), "%s%s", base, nome_modulo);
    }

    if (ja_carregado(caminho)) {
        qtd_erros_modulos++;
        fprintf(stderr, "Erro: modulo circular ou duplicado '%s'.\n", caminho);
        return 0;
    }

    if (!existe_arquivo(caminho)) {
        qtd_erros_modulos++;
        fprintf(stderr, "Erro: modulo nao encontrado '%s'.\n", caminho);
        return 0;
    }

    if (qtd_modulos >= MAX_MODULOS) {
        fprintf(stderr, "Erro: limite de modulos excedido.\n");
        return 0;
    }

    snprintf(modulos[qtd_modulos], sizeof(modulos[qtd_modulos]), "%s", caminho);
    qtd_modulos++;
    return 1;
}

int modulo_quantidade(void) {
    return qtd_modulos;
}

int modulo_quantidade_erros(void) {
    return qtd_erros_modulos;
}

const char* modulo_obter(int indice) {
    if (indice < 0 || indice >= qtd_modulos) return NULL;
    return modulos[indice];
}
