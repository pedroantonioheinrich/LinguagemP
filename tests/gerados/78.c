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
int qtd;
} Produto;

double calcular(Produto p) {
    return p.preco * p.qtd;
    
}

int main() {
    Produto lista[2];
    double totalGeral = 0.0;
    lista[0].nome = "Teclado";
    lista[0].preco = 100.0;
    lista[0].qtd = 2;
    lista[1].nome = "Mouse";
    lista[1].preco = 50.0;
    lista[1].qtd = 5;
    printf("--- Relatorio de Estoque ---");
    int i;
    for (i = 0; i <= 1; i++) {
        double subtotal = calcular(lista[i]);
        totalGeral = totalGeral + subtotal;
        printf("%s", lista[i].nome);
        printf("Subtotal:");
        printf("%g", subtotal);
        
    }
    printf("Total Geral:");
    printf("%g", totalGeral);
    
}
