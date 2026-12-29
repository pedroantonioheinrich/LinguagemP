#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int fib(int n) {
    if (n <= 1) {
        return n;
        
    }
    return fib(n - 1) + fib(n - 2);
    
}

int main() {
    printf("Fibonacci de 6 (deve ser 8):");
    printf("%d", fib(6));
    
}
