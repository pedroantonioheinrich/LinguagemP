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
    int saldo =  - 50;
    double temperatura =  - 10.5;
    printf("--- Negativos ---");
    printf("%d", saldo);
    printf("%g", temperatura);
    int notas[3];
    notas[0] = 10;
    notas[1] =  - 5;
    notas[2] = 8;
    printf("--- Array ---");
    printf("%d", notas[1]);
    int matriz[2][2];
    matriz[0][0] = 1;
    matriz[1][1] =  - 99;
    printf("--- Matriz ---");
    printf("%d", matriz[1][1]);
    
}
