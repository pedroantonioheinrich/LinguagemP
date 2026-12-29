#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int somar(int a, int b) {
    return a + b;
    
}

int main() {
    int resultado = somar(10, 20);
    printf("%d", resultado);
    
}
