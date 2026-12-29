#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lp_gc.h"

typedef struct BlocoGC {
    struct BlocoGC* proximo;
    size_t tamanho;
    unsigned char marcado;
    max_align_t alinhamento; /* garante alinhamento maximo do payload */
} BlocoGC;

#define LP_OFFSET_PAYLOAD (offsetof(BlocoGC, alinhamento) + sizeof(max_align_t))
#define LP_PAYLOAD(b) ((void*)((char*)(b) + LP_OFFSET_PAYLOAD))

#define LP_MAX_RAIZES 512
#define LP_LIMIAR_ALOCACOES 512

static BlocoGC* lista_blocos = NULL;
static void* raizes[LP_MAX_RAIZES];
static int qtd_raizes = 0;
static void* base_pilha = NULL;
static int inicializado = 0;
static int coletando = 0;
static size_t contador_alocacoes = 0;
static size_t total_bytes_vivos = 0;
static size_t total_colecoes = 0;

__attribute__((constructor))
static void lp_gc_construtor(void) {
    lp_gc_iniciar();
}

__attribute__((destructor))
static void lp_gc_destrutor(void) {
    lp_gc_finalizar();
}

__attribute__((noinline))
static void* capturar_base_pilha(void) {
    return __builtin_frame_address(0);
}

void lp_gc_iniciar(void) {
    if (inicializado) return;
    base_pilha = capturar_base_pilha();
    inicializado = 1;
}

void lp_gc_registrar_raiz(void** endereco) {
    if (!endereco) return;
    for (int i = 0; i < qtd_raizes; i++) {
        if (raizes[i] == (void*)endereco) return;
    }
    if (qtd_raizes < LP_MAX_RAIZES) raizes[qtd_raizes++] = (void*)endereco;
}

static int bloco_contem(BlocoGC* b, uintptr_t p) {
    uintptr_t inicio = (uintptr_t)LP_PAYLOAD(b);
    return p >= inicio && p < inicio + b->tamanho;
}

static BlocoGC* bloco_de(uintptr_t p, int* tem_interior) {
    for (BlocoGC* b = lista_blocos; b; b = b->proximo) {
        if (bloco_contem(b, p)) {
            *tem_interior = p != (uintptr_t)LP_PAYLOAD(b);
            return b;
        }
    }
    (void)tem_interior;
    return NULL;
}

static void marcar_intervalo(uintptr_t inicio, uintptr_t fim) {
    if (inicio > fim) {
        uintptr_t tmp = inicio;
        inicio = fim;
        fim = tmp;
    }
    /* Limita o intervalo para evitar varreduras absurdas em pilhas corrompidas. */
    if (fim - inicio > (uintptr_t)(64 * 1024 * 1024)) return;

    for (uintptr_t p = inicio; p + sizeof(void*) <= fim; p += sizeof(void*)) {
        uintptr_t candidato;
        memcpy(&candidato, (const void*)p, sizeof(candidato));
        int interior = 0;
        BlocoGC* b = bloco_de(candidato, &interior);
        if (b) b->marcado = 1;
        (void)interior;
    }
}

void lp_gc_coletar(void) {
    if (!inicializado || coletando) return;
    coletando = 1;

    for (BlocoGC* b = lista_blocos; b; b = b->proximo) b->marcado = 0;

    for (int i = 0; i < qtd_raizes; i++) {
        uintptr_t candidato = 0;
        memcpy(&candidato, raizes[i], sizeof(candidato));
        int interior = 0;
        BlocoGC* b = bloco_de(candidato, &interior);
        if (b) b->marcado = 1;
    }

    int sentinela = 0;
    marcar_intervalo((uintptr_t)&sentinela, (uintptr_t)base_pilha);

    BlocoGC** ligacao = &lista_blocos;
    total_bytes_vivos = 0;
    while (*ligacao) {
        BlocoGC* b = *ligacao;
        if (b->marcado) {
            total_bytes_vivos += b->tamanho;
            ligacao = &b->proximo;
        } else {
            *ligacao = b->proximo;
            free(b);
        }
    }

    total_colecoes++;
    coletando = 0;
}

void* lp_gc_alocar(size_t bytes) {
    lp_gc_iniciar();
    if (bytes == 0) bytes = 1;
    BlocoGC* b = (BlocoGC*)malloc(sizeof(BlocoGC) + LP_OFFSET_PAYLOAD + bytes);
    if (!b) return NULL;
    b->proximo = lista_blocos;
    b->tamanho = bytes;
    b->marcado = 0;
    lista_blocos = b;
    total_bytes_vivos += bytes;
    contador_alocacoes++;

    if (!coletando && contador_alocacoes >= LP_LIMIAR_ALOCACOES) {
        contador_alocacoes = 0;
        lp_gc_coletar();
    }
    return LP_PAYLOAD(b);
}

char* lp_gc_duplicar_texto(const char* texto) {
    if (!texto) return NULL;
    size_t n = strlen(texto) + 1;
    char* copia = (char*)lp_gc_alocar(n);
    if (copia) memcpy(copia, texto, n);
    return copia;
}

char* lp_gc_concatenar_texto(const char* a, const char* b) {
    const char* sa = a ? a : "";
    const char* sb = b ? b : "";
    size_t na = strlen(sa);
    size_t nb = strlen(sb);
    char* resultado = (char*)lp_gc_alocar(na + nb + 1);
    if (!resultado) return (char*)sa;
    memcpy(resultado, sa, na);
    memcpy(resultado + na, sb, nb + 1);
    return resultado;
}

void lp_gc_finalizar(void) {
    BlocoGC* b = lista_blocos;
    while (b) {
        BlocoGC* prox = b->proximo;
        free(b);
        b = prox;
    }
    lista_blocos = NULL;
    total_bytes_vivos = 0;
    inicializado = 0;
}

size_t lp_gc_bytes_vivos(void) {
    return total_bytes_vivos;
}

size_t lp_gc_quantidade_colecoes(void) {
    return total_colecoes;
}
