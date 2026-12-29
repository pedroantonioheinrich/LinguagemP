#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int fatorial(int n) {
    if (n <= 1) {
        return 1;
        
    }
    return n * fatorial(n - 1);
    
}

int main() {
    int num;
    printf("Digite um numero para calcular o fatorial:");
    scanf("%d", &num);
    int res = fatorial(num);
    printf("O fatorial e:");
    printf("%d", res);
    
}
