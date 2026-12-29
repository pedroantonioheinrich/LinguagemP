#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int main() {
    int pino = 13;
    int contador = 0;
    int limite = 0;
    printf("Quantas vezes o LED deve piscar?");
    limite = ler_numero();
    while (contador < limite) {
        printf("Piscando...");
        ligar(pino);
        esperar(500);
        desligar(pino);
        esperar(500);
        contador = contador + 1;
        
    }
    printf("Ciclo de automacao finalizado.");
    return 0;
    
}
