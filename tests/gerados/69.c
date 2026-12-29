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
int pontos;
} Jogador;

int main() {
    int mapa[3][3];
    int i;
    int j;
    int nivel;
    Jogador p1;
    p1.id = 1;
    p1.pontos = 100;
    nivel = 2;
    printf("--- Iniciando Teste de Logica Composta ---");
    for (i = 0; i <= 3; i++) {
        for (j = 0; j <= 3; j++) {
            mapa[i][j] = i + j;
            
        }
        
    }
    if (mapa[1][1] == 2 && p1.pontos >= 100) {
        printf("Teste 1: Sucesso - Matriz e Pontos validados com 'e'");
        
    }
    else {
        printf("Teste 1: Falha");
        
    }
    if (nivel == 1 || p1.id == 1) {
        printf("Teste 2: Sucesso - Identificador validado com 'ou'");
        
    }
    printf("Resultado da expressao logica direta (deve ser 1):");
    printf("%d", mapa[2][2] > 0 && nivel < 5);
    int valor_final;
    valor_final = mapa[2][2];
    if (valor_final == 4 && (nivel == 2 || p1.id == 0)) {
        printf("Teste 4: Sucesso - Logica aninhada e Matriz");
        
    }
    printf("--- Fim dos Testes V30.0 ---");
    
}
