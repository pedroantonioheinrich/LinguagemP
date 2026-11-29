#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "biblioteca_padrao.h"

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

void ler_dados(char* buffer) {
    if (buffer) scanf(" %255s", buffer);
}

size_t tamanho_texto(const char* texto) {
    return texto ? strlen(texto) : 0;
}
