#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"

int fibonacci(int n) {
    if (n <= 1) {
        return n;
        
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
    
}

int main() {
    printf("--- Sequencia Fibonacci ---");
    int resultado = fibonacci(10);
    printf("O 10o termo eh:");
    printf("%d", resultado);
    
}
