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
    int botao = ler_numero();
    int LED = 13;
    if (botao == 1) {
        printf("Botao pressionado! Ligando LED...");
        ligar(LED);
        
    }
    else {
        printf("Aguardando...");
        desligar(LED);
        
    }
    return 0;
    
}
