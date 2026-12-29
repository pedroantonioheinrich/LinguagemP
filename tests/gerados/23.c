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
    int limite;
    printf("Digite o limite para o loop PARA:");
    scanf("%d", &limite);
    int i;
    for (i = 1; i <= limite; i = i + 1) {
        printf("%d", i);
        
    }
    printf("Fim do loop!");
    
}
