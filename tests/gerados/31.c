#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"

typedef struct {
int ano;
double preco;
} Carro;

int main() {
    Carro meuCarro;
    meuCarro.ano = 2025;
    meuCarro.preco = 55000.50;
    printf("Ano do carro:");
    printf("%g", meuCarro.ano);
    
}
