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
int x;
int y;
} Posicao;

int calcular_soma(int a, int b) {
    return a + b;
    
}

int main() {
    int grade[3][3];
    int i;
    int j;
    int contador;
    contador = 1;
    printf("--- Inicializando Matriz 3x3 ---");
    for (i = 0; i <= 3; i++) {
        for (j = 0; j <= 3; j++) {
            grade[i][j] = contador;
            contador = contador + 1;
            
        }
        
    }
    printf("Valor na posicao [1][1]:");
    printf("%d", grade[1][1]);
    Posicao ponto;
    ponto.x = grade[0][0];
    ponto.y = grade[2][2];
    printf("Coordenada X do registro:");
    printf("%d", ponto.x);
    if (grade[2][2] > 5) {
        printf("O ultimo elemento eh maior que 5");
        
    }
    else {
        printf("O ultimo elemento eh pequeno");
        
    }
    printf("Teste finalizado com sucesso!");
    
}
