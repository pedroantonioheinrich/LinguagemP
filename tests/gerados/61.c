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
    int i;
    printf("--- Teste Padrao Simplificado ---");
    for (i = 1; i <= 5; i++) {
        printf("%d", i);
        
    }
    printf("--- Teste Padrao C ---");
    for (i = 10; i > 0; i = i - 2) {
        printf("%d", i);
        
    }
    
}
