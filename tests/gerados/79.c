#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int BASE = 2;
double PI = 3.14159;
typedef struct {
double valor;
char* unidade;
} Medida;

double area_circulo(double raio) {
    return PI * potencia(raio, BASE);
    
}

int main() {
    printf("%d", valor_absoluto( - 15));
    printf("%g", raiz(25.0));
    printf("%g", potencia(2.0, 8));
    printf("%d", arredondar(3.6));
    printf("%s", inteiro_para_cadeia(42));
    printf("%s", real_para_cadeia(1.5));
    Medida m;
    m.valor = area_circulo(2.0);
    m.unidade = "cm2";
    printf("%s", m.unidade);
    printf("%g", m.valor);
    
}
