#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int somar(int x, int y) {
    return x + y;
    
}

void saudacao(char* nome) {
    printf("Ola ");
    printf("%s", nome);
    
}

int fatorial(int n) {
    if (n <= 1) {
        return 1;
        
    }
    return n * fatorial(n - 1);
    
}

int main() {
    int resultado;
    resultado = somar(10, 5);
    printf("%d", resultado);
    saudacao("Pedro");
    int fat;
    fat = fatorial(5);
    printf("%d", fat);
    
}
