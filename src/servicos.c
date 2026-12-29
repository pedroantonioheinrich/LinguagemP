#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include "servicos.h"
#include "efeitos.h"
#include "lp_gc.h"

unsigned efeitos_do_nome(const char* nome) {
    if (!nome) return 0;
    if (strcmp(nome, "io") == 0) return EFX_IO;
    if (strcmp(nome, "fs") == 0) return EFX_FS;
    if (strcmp(nome, "rede") == 0) return EFX_REDE;
    if (strcmp(nome, "relogio") == 0) return EFX_RELOGIO;
    if (strcmp(nome, "hardware") == 0) return EFX_HARDWARE;
    if (strcmp(nome, "aleatorio") == 0) return EFX_ALEATORIO;
    return 0;
}

const char* efeitos_para_texto(unsigned mascara) {
    static char buf[256];
    buf[0] = '\0';
    struct { unsigned bit; const char* nome; } nomes[] = {
        {EFX_IO, "io"}, {EFX_FS, "fs"}, {EFX_REDE, "rede"},
        {EFX_RELOGIO, "relogio"}, {EFX_HARDWARE, "hardware"},
        {EFX_ALEATORIO, "aleatorio"}
    };
    for (size_t i = 0; i < sizeof(nomes) / sizeof(nomes[0]); i++) {
        if (mascara & nomes[i].bit) {
            if (buf[0]) strcat(buf, ", ");
            strcat(buf, nomes[i].nome);
        }
    }
    return buf[0] ? buf : "nenhum";
}

typedef struct {
    int em_teste;
    char* fs_conteudo;
    char* fs_ultimo_caminho;
    char* fs_ultimos_dados;
    char* rede_conteudo;
    int relogio_injetado;
    long relogio_ms;
    int aleatorio_injetado;
    int aleatorio_valor;
    char teste_nome[128];
    int teste_falhas;
    int total_ok;
    int total_falhas;
} EstadoServicos;

static EstadoServicos estado;

void lp_servicos_resetar(void) {
    memset(&estado, 0, sizeof(estado));
}

void lp_teste_iniciar(const char* nome) {
    snprintf(estado.teste_nome, sizeof(estado.teste_nome), "%s", nome ? nome : "<sem nome>");
    estado.em_teste = 1;
    estado.teste_falhas = 0;
    estado.fs_conteudo = NULL;
    estado.fs_ultimo_caminho = NULL;
    estado.fs_ultimos_dados = NULL;
    estado.rede_conteudo = NULL;
    estado.relogio_injetado = 0;
    estado.aleatorio_injetado = 0;
}

void lp_prover_texto(const char* servico, const char* valor) {
    if (!servico) return;
    if (strcmp(servico, "fs") == 0) estado.fs_conteudo = lp_gc_duplicar_texto(valor ? valor : "");
    else if (strcmp(servico, "rede") == 0) estado.rede_conteudo = lp_gc_duplicar_texto(valor ? valor : "");
    else if (strcmp(servico, "fs_escrita") == 0) estado.fs_ultimos_dados = lp_gc_duplicar_texto(valor ? valor : "");
}

void lp_prover_inteiro(const char* servico, int valor) {
    if (!servico) return;
    if (strcmp(servico, "relogio") == 0) {
        estado.relogio_injetado = 1;
        estado.relogio_ms = valor;
    } else if (strcmp(servico, "aleatorio") == 0) {
        estado.aleatorio_injetado = 1;
        estado.aleatorio_valor = valor;
    }
}

void lp_afirmar(int condicao, const char* expressao, int linha) {
    if (condicao) {
        printf("  [OK] %s (linha %d)\n", expressao ? expressao : "afirmar", linha);
    } else {
        printf("  [FALHOU] %s (linha %d)\n", expressao ? expressao : "afirmar", linha);
        estado.teste_falhas++;
    }
}

void lp_teste_finalizar(void) {
    if (estado.teste_falhas == 0) {
        printf("BLOOD TEST [PASSOU]: %s\n", estado.teste_nome);
        estado.total_ok++;
    } else {
        printf("BLOOD TEST [FALHOU]: %s (%d afirmacao(oes))\n",
               estado.teste_nome, estado.teste_falhas);
        estado.total_falhas++;
    }
    estado.em_teste = 0;
}

__attribute__((destructor))
static void lp_relatorio_blood(void) {
    int total = estado.total_ok + estado.total_falhas;
    if (total == 0) return;
    printf("Blood tests: %d passaram, %d falharam\n", estado.total_ok, estado.total_falhas);
    if (estado.total_falhas > 0) _exit(1);
}

int lp_agora(void) {
    if (estado.relogio_injetado) return (int)estado.relogio_ms;
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (int)((long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

char* lp_ler_arquivo(const char* caminho) {
    if (estado.fs_conteudo) return lp_gc_duplicar_texto(estado.fs_conteudo);
    if (!caminho) return lp_gc_duplicar_texto("");
    FILE* f = fopen(caminho, "rb");
    if (!f) return lp_gc_duplicar_texto("");
    char buffer[8192];
    size_t n = fread(buffer, 1, sizeof(buffer) - 1, f);
    buffer[n] = '\0';
    fclose(f);
    return lp_gc_duplicar_texto(buffer);
}

void lp_escrever_arquivo(const char* caminho, const char* dados) {
    if (estado.em_teste) {
        estado.fs_ultimo_caminho = lp_gc_duplicar_texto(caminho ? caminho : "");
        if (!estado.fs_ultimos_dados) estado.fs_ultimos_dados = lp_gc_duplicar_texto(dados ? dados : "");
        return;
    }
    if (!caminho) return;
    FILE* f = fopen(caminho, "wb");
    if (!f) return;
    if (dados) fwrite(dados, 1, strlen(dados), f);
    fclose(f);
}

char* lp_requisitar(const char* url) {
    (void)url;
    if (estado.rede_conteudo) return lp_gc_duplicar_texto(estado.rede_conteudo);
    return lp_gc_duplicar_texto("");
}

int lp_aleatorio(void) {
    if (estado.aleatorio_injetado) return estado.aleatorio_valor;
    return rand() % 100000;
}
