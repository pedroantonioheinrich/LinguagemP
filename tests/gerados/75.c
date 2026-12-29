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
    int lista[3];
    lista[0] = 10;
    lista[1] = 20;
    lista[2] = 30;
    printf("Valor na posicao 1:");
    printf("%d", lista[1]);
    int soma;
    soma = lista[0] + lista[2];
    printf("Soma do primeiro com o ultimo:");
    printf("%d", soma);
    
}
