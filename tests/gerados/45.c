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
    int idade = 20;
    int tem_carteira = 1;
    if (idade >= 18 && tem_carteira == 1) {
        printf("Pode dirigir!");
        
    }
    if ((!(idade < 18))) {
        printf("Maior de idade confirmado por NAO.");
        
    }
    
}
