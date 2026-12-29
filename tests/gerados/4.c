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
    int contador = 1;
    int limite;
    printf("Ate quanto quer contar?");
    scanf("%d", &limite);
    while (contador <= limite) {
        if (contador == 5) {
            printf("Meio do caminho (5)...");
            
        }
        else {
            printf("%d", contador);
            
        }
        contador = contador + 1;
        
    }
    printf("Fim da contagem!");
    
}
