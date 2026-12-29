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
char* nome;
double preco;
} Produto;

double aplicar_desconto(double valor, double taxa) {
    return valor * (1.0 - taxa);
    
}

int main() {
    int notas[3];
    notas[0] = 10;
    notas[1] = 8;
    notas[2] = 9;
    printf("--- TESTE 1: VETORES ---");
    printf("Nota 1:");
    printf("%d", notas[0]);
    Produto p1;
    p1.nome = "Monitor";
    p1.preco = 1200.0;
    printf("--- TESTE 2: REGISTROS E FUNCOES ---");
    printf("Produto:");
    printf("%s", p1.nome);
    printf("Preco original:");
    printf("%g", p1.preco);
    double preco_final;
    preco_final = aplicar_desconto(p1.preco, 0.10);
    printf("Preco com 10% de desconto:");
    printf("%g", preco_final);
    printf("--- TESTE 3: LOOP COM VETOR ---");
    int i;
    i = 0;
    while (i < 3) {
        printf("Lendo nota do indice:");
        printf("%d", i);
        printf("%d", notas[i]);
        i = i + 1;
        
    }
    
}
