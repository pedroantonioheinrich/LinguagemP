#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

typedef struct {
int pino;
bool ativo;
} Sensor;

int main() {
    Sensor porta;
    porta.pino = 5;
    porta.ativo = 1;
    printf("--- Teste de Automacao ---");
    if (porta.ativo) {
        printf("Status: Porta Aberta!");
        ligar(porta.pino);
        printf("Acao: Alarme ligado no pino 5");
        
    }
    else {
        printf("Status: Porta Fechada.");
        desligar(porta.pino);
        
    }
    
}
