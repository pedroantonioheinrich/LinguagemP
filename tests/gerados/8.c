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
    if (n == 0) {
        return 1;
        
    }
    else {
        return n * fatorial(n - 1);
        
    }
    
}

int main() {
    int num;
    int res;
    printf("Digite um numero para calcular o fatorial:");
    scanf("%d", &num);
    res = fatorial(num);
    printf("O fatorial eh:");
    printf("%d", res);
    
}
