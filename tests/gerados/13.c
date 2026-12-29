#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

double calcular_area(double base, double altura) {
    return base * altura;
    
}

void saudacao() {
    printf("Bem-vindo ao sistema de calculo!");
    
}

int main() {
    saudacao();
    double b;
    double a;
    double resultado;
    printf("Digite a base:");
    b = ler_numero();
    printf("Digite a altura:");
    a = ler_numero();
    resultado = calcular_area(b, a);
    printf("A area do retangulo eh:");
    printf("%g", resultado);
    
}
