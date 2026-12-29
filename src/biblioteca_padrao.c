#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include "biblioteca_padrao.h"
#include "lp_gc.h"

char* lp_juntar(const char* destino, const char* origem) {
    return lp_gc_concatenar_texto(destino, origem);
}

void ligar(int pino) {
    printf("LED %d ON\n", pino);
}

void desligar(int pino) {
    printf("LED %d OFF\n", pino);
}

void esperar(int milissegundos) {
    if (milissegundos > 0) usleep((useconds_t)(milissegundos * 1000));
}

void lp_exibir_alerta(const char* mensagem) {
    printf("ALERTA: %s\n", mensagem ? mensagem : "");
}

double ler_numero(void) {
    double numero = 0.0;
    scanf("%lf", &numero);
    return numero;
}

void ler_dados(char** destino) {
    char tmp[256];
    if (destino && scanf(" %255s", tmp) == 1) {
        char* copia = lp_gc_duplicar_texto(tmp);
        if (copia) *destino = copia;
    }
}

size_t tamanho_texto(const char* texto) {
    return texto ? strlen(texto) : 0;
}

int valor_absoluto(int n) {
    return n < 0 ? -n : n;
}

double raiz(double x) {
    return x >= 0 ? sqrt(x) : 0.0;
}

double potencia(double base, int expoente) {
    return pow(base, (double)expoente);
}

int arredondar(double x) {
    return (int)(x >= 0 ? floor(x + 0.5) : ceil(x - 0.5));
}

char* inteiro_para_cadeia(int n) {
    char tmp[32];
    snprintf(tmp, sizeof(tmp), "%d", n);
    return lp_gc_duplicar_texto(tmp);
}

char* real_para_cadeia(double x) {
    char tmp[64];
    snprintf(tmp, sizeof(tmp), "%g", x);
    return lp_gc_duplicar_texto(tmp);
}

void lp_verificar_refinamento(double valor, double minimo, double maximo,
                             const char* nome, int linha) {
    if (valor < minimo || valor > maximo) {
        fprintf(stderr,
                "Erro Semantico [REF005] linha %d: valor %g viola o refinamento de '%s' (%g..%g)\n",
                linha > 0 ? linha : 0, valor, nome ? nome : "<expressao>", minimo, maximo);
        exit(1);
    }
}
