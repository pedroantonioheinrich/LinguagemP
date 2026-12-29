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
    int valores[3];
    valores[0] = 10;
    valores[1] = 20;
    bool teste = (valores[0] == 10) && (valores[1] > 15);
    if (teste) {
        printf("Vetores e Operadores Logicos: OK!");
        
    }
    
}
