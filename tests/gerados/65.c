#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

double somar(double a, double b) {
    return a + b;
    
}

int main() {
    double res;
    res = somar(15.5, 4.5);
    printf("Resultado (deve ser 20):");
    printf("%g", res);
    
}
