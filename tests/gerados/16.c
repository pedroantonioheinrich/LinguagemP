#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int main() {
    int mat[2][2];
    int i;
    int j;
    printf("Digite os 4 valores da matriz 2x2:");
    for (i = 0; i < 2; i = i + 1) {
        for (j = 0; j < 2; j = j + 1) {
            scanf("%d", &mat[i][j]);
            
        }
        
    }
    printf("Voce digitou:");
    for (i = 0; i < 2; i = i + 1) {
        printf("%d", mat[i][0]);
        printf("%d", mat[i][1]);
        
    }
    
}
