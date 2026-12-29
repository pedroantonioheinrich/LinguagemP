#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

double calcular_media(double n1, double n2) {
    return (n1 + n2) / 2;
    
}

void aviso_fim() {
    printf("Programa finalizado.");
    
}

int main() {
    double m = calcular_media(10.5, 7.5);
    printf("%g", m);
    aviso_fim();
    
}
