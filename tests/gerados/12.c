#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

double calcular_dobro(double n) {
    return n * 2;
    
}

int main() {
    double x;
    printf("Digite um numero para dobrar:");
    x = ler_numero();
    double resultado = calcular_dobro(x);
    printf("O dobro e:");
    printf("%g", resultado);
    
}
