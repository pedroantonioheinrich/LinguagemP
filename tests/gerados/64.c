#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int x = 10;
void muda_x() {
    int x = 50;
    printf("Local x (deve ser 50):");
    printf("%d", x);
    
}

int main() {
    muda_x();
    printf("Global x (deve ser 10):");
    printf("%d", x);
    
}
