#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int eh_par(int n) {
    if (n == (n / 2) * 2) {
        return 1;
        
    }
    return 0;
    
}

int main() {
    printf("10 eh par? (1-Sim, 0-Nao):");
    printf("%d", eh_par(10));
    printf("7 eh par? (1-Sim, 0-Nao):");
    printf("%d", eh_par(7));
    
}
