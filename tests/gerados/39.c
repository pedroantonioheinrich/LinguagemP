#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

typedef struct {
int id;
double nota;
} Estudante;

int contador_global = 0;
Estudante lista[2];
int calcular_fib(int n) {
    if (n <= 1) {
        return n;
        
    }
    return calcular_fib(n - 1) + calcular_fib(n - 2);
    
}

double processar_estudante(double bonus) {
    int contador_global = 100;
    double media;
    printf("--- Interno da Funcao ---");
    printf("Shadowing contador (deve ser 100):");
    printf("%d", contador_global);
    media = (lista[0].nota + lista[1].nota) / 2;
    return media + bonus;
    
}

int main() {
    printf("=== TESTE FINAL SUPREMO DA LINGUAGEM P ===");
    lista[0].id = 1;
    lista[0].nota = 7.5;
    lista[1].id = 2;
    lista[1].nota = 9.5;
    printf("Media com bonus de 0.5 (deve ser 9.0):");
    printf("%g", processar_estudante(0.5));
    printf("Contador Global (deve ser 0):");
    printf("%d", contador_global);
    printf("Fibonacci de 7 (deve ser 13):");
    printf("%d", calcular_fib(7));
    printf("=== FIM DOS TESTES ===");
    
}
