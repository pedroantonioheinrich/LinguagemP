#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int calcular_dobro(int n) {
    return n * 2;
    
}

int main() {
    printf("Digite um numero:");
    int valor = ler_numero();
    int resultado = calcular_dobro(valor);
    printf("O dobro e:");
    printf("%d", resultado);
    
}
