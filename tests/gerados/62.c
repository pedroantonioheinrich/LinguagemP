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
    int numeros[3];
    numeros[0] = 10;
    numeros[1] = 20;
    numeros[2] = 30;
    int soma = numeros[0] + numeros[1] + numeros[2];
    printf("A soma dos elementos do vetor e:");
    printf("%d", soma);
    
}
