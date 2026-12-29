#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"

typedef struct {
int x;
int y;
} Ponto;

int main() {
    Ponto p;
    p.x = 100;
    p.y = 200;
    printf("Coordenada X:");
    printf("%d", p.x);
    printf("Coordenada Y:");
    printf("%d", p.y);
    
}
