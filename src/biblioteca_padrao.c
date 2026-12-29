#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include "biblioteca_padrao.h"

char* lp_juntar(const char* destino, const char* origem) {
    const char* a = destino ? destino : "";
    const char* b = origem ? origem : "";
    size_t n = strlen(a) + strlen(b) + 1;
    char* resultado = (char*)malloc(n);
    if (!resultado) return (char*)a;
    memcpy(resultado, a, strlen(a));
    memcpy(resultado + strlen(a), b, strlen(b) + 1);
    return resultado;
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
        size_t len = strlen(tmp) + 1;
        char* copia = (char*)malloc(len);
        if (copia) {
            memcpy(copia, tmp, len);
            *destino = copia;
        }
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
    char* buffer = (char*)malloc(32);
    if (!buffer) return "";
    snprintf(buffer, 32, "%d", n);
    return buffer;
}

char* real_para_cadeia(double x) {
    char* buffer = (char*)malloc(64);
    if (!buffer) return "";
    snprintf(buffer, 64, "%g", x);
    return buffer;
}
