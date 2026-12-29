#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

void contar_ate_tres() {
    int i;
    for (i = 1; i <= 3; i = i + 1) {
        printf("%d", i);
        
    }
    
}

int main() {
    int i;
    for (i = 1; i <= 2; i = i + 1) {
        printf("Loop principal:");
        contar_ate_tres();
        
    }
    
}
