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
    int mat[3][3];
    int i;
    int j;
    for (i = 0; i < 3; i = i + 1) {
        for (j = 0; j < 3; j = j + 1) {
            if (i == j) {
                mat[i][j] = 1;
                
            }
            else {
                mat[i][j] = 0;
                
            }
            
        }
        
    }
    printf("Matriz Identidade:");
    for (i = 0; i < 3; i = i + 1) {
        printf("%d", mat[i][0]);
        printf("%d", mat[i][1]);
        printf("%d", mat[i][2]);
        
    }
    
}
