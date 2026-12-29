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
    int cooler = 13;
    double temperatura = 0.0;
    printf("Digite a temperatura atual:");
    temperatura = ler_numero();
    if (temperatura > 30.0) {
        printf("ALERTA: Superaquecimento!");
        ligar(cooler);
        
    }
    else {
        printf("Temperatura normal.");
        desligar(cooler);
        
    }
    return 0;
    
}
