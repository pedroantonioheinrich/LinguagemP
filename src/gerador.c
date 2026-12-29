#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "gerador.h"
#include "logs.h"

static FILE* arquivo_saida = NULL;
static int ultimo_foi_g = 0;

/* Captura temporaria de texto gerado (pilha para capturas aninhadas) */
typedef struct {
    char* buffer;
    size_t tamanho;
    size_t capacidade;
} Captura;

#define MAX_CAPTURAS 32
static Captura pilha_capturas[MAX_CAPTURAS];
static int qtd_capturas = 0;

static void captura_anexar(const char* texto, size_t len) {
    if (qtd_capturas <= 0) return;
    Captura* cap = &pilha_capturas[qtd_capturas - 1];
    if (cap->tamanho + len + 1 > cap->capacidade) {
        size_t nova = cap->capacidade ? cap->capacidade * 2 : 256;
        while (nova < cap->tamanho + len + 1) nova *= 2;
        char* novo = realloc(cap->buffer, nova);
        if (!novo) return;
        cap->buffer = novo;
        cap->capacidade = nova;
    }
    memcpy(cap->buffer + cap->tamanho, texto, len);
    cap->tamanho += len;
    cap->buffer[cap->tamanho] = '\0';
}

void gerador_iniciar_captura(void) {
    if (qtd_capturas >= MAX_CAPTURAS) return;
    memset(&pilha_capturas[qtd_capturas], 0, sizeof(Captura));
    qtd_capturas++;
}

char* gerador_finalizar_captura(void) {
    if (qtd_capturas <= 0) {
        char* vazio = calloc(1, 1);
        return vazio;
    }
    qtd_capturas--;
    Captura* cap = &pilha_capturas[qtd_capturas];
    char* resultado = cap->buffer;
    if (!resultado) resultado = calloc(1, 1);
    else if (cap->tamanho == 0) resultado[0] = '\0';
    cap->buffer = NULL;
    cap->tamanho = 0;
    cap->capacidade = 0;
    return resultado;
}

void gerador_abrir(const char* nome_arquivo) {
    arquivo_saida = fopen(nome_arquivo, "w");
    if (!arquivo_saida) {
        P_LOG_ERRO("Nao foi possivel abrir o arquivo de saida para geracao de codigo.");
        return;
    }
    #ifdef DEBUG
    printf("[DEBUG] Gerador: Arquivo '%s' aberto com sucesso.\n", nome_arquivo);
    #endif
}

void gerador_escrever(const char* texto) {
    if (!texto) return;
    if (qtd_capturas > 0) {
        captura_anexar(texto, strlen(texto));
        return;
    }
    if (arquivo_saida) {
        #ifdef DEBUG
        printf("[FILE-WRITE] Escrevendo: '%s'\n", texto);
        #endif
        fprintf(arquivo_saida, "%s", texto);
        fflush(arquivo_saida);
        if (strstr(texto, "%g") != NULL) ultimo_foi_g = 1;
        else if (strchr(texto, ';') != NULL || strchr(texto, '}') != NULL) ultimo_foi_g = 0;
    }
}

void gerador_escrever_formatado(const char* formato, ...) {
    if (!formato) return;
    va_list args;
    va_start(args, formato);
    if (qtd_capturas > 0) {
        va_list copia;
        va_copy(copia, args);
        int n = vsnprintf(NULL, 0, formato, copia);
        va_end(copia);
        if (n > 0) {
            char* temp = malloc((size_t)n + 1);
            if (temp) {
                vsnprintf(temp, (size_t)n + 1, formato, args);
                captura_anexar(temp, (size_t)n);
                free(temp);
            }
        }
    } else if (arquivo_saida) {
        vfprintf(arquivo_saida, formato, args);
        fflush(arquivo_saida);
    }
    va_end(args);
}

int gerador_ultimo_foi_g() {
    return ultimo_foi_g;
}

void gerador_fechar() {
    if (arquivo_saida) {
        fflush(arquivo_saida);
        fclose(arquivo_saida);
        arquivo_saida = NULL;
        #ifdef DEBUG
        printf("[DEBUG] Gerador: Arquivo fechado com sucesso.\n");
        #endif
    }
}
