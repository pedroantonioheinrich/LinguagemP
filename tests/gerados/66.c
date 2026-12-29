#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int notas[3];
double calcular_media() {
    return (notas[0] + notas[1] + notas[2]) / 3;
    
}

int main() {
    notas[0] = 10;
    notas[1] = 8;
    notas[2] = 6;
    printf("Media (deve ser 8):");
    printf("%g", calcular_media());
    
}
