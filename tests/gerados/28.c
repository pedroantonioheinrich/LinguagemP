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
    int LED = 13;
    int i = 1;
    while (i <= 10) {
        if (i % 2 == 0) {
            printf("Numero par detectado:");
            printf("%d", i);
            ligar(LED);
            
        }
        else {
            desligar(LED);
            
        }
        i = i + 1;
        
    }
    return 0;
    
}
