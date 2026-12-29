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
    printf("--- Teste Versão 1.1 ---");
    int x = 10;
    x += 5;
    printf("X deve ser 15:");
    printf("%d", x);
    printf("Contagem com PARA:");
    for (int i = 1; i <= 5; i += 1) {
        printf("%d", i);
        ligar(13);
        esperar(100);
        desligar(13);
        
    }
    
}
