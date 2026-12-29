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
    int LED = 13;
    printf("Iniciando Monitoramento...");
    while (1) {
        int botao = ler_numero();
        if (botao == 1) {
            ligar(LED);
            printf("Status: ATIVO");
            
        }
        else {
            desligar(LED);
            
        }
        esperar(500);
        
    }
    return 0;
    
}
