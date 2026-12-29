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
    int sensor = 1;
    int luminosidade = 5;
    if (sensor == 1 && luminosidade < 10) {
        printf("Ambiente escuro com presenca. Ligando luz...");
        ligar(13);
        
    }
    else {
        printf("Condicoes nao atendidas.");
        
    }
    return 0;
    
}
