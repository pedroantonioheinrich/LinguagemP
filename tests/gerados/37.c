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
    int contador;
    contador = 0;
    printf("--- TESTE DO LOOP ENQUANTO ---");
    while (contador < 5) {
        printf("Contagem atual:");
        printf("%d", contador);
        contador = contador + 1;
        
    }
    printf("Fim do loop!");
    
}
