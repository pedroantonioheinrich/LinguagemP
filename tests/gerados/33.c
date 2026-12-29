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
    int i;
    int numeros[5];
    printf("Preenchendo vetor...");
    for (i = 0; i <= 4; i++) {
        numeros[i] = i * 10;
        
    }
    printf("Valores no vetor:");
    for (i = 0; i <= 4; i++) {
        printf("%d", numeros[i]);
        
    }
    
}
