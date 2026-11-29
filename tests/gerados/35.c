#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"

int main() {
    int LED = 13;
    printf("Iniciando Sequencia de Hardware...");
    ligar(LED);
    esperar(1000);
    desligar(LED);
    printf("Fim do Ciclo.");
    return 0;
    
}
