#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int soma(int a, int b) {
    return a + b;
    
}

double pi() {
    return 3.1415;
    
}

void linha() {
    printf("--------------------");
    
}

int x;
void testar_escopo() {
    int x;
    x = 50;
    printf("Local x (deve ser 50):");
    printf("%d", x);
    
}

int fatorial(int n) {
    if (n <= 1) {
        return 1;
        
    }
    return n * fatorial(n - 1);
    
}

int fibonacci(int n) {
    if (n <= 1) {
        return n;
        
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
    
}

typedef struct {
char* nome;
int idade;
} Pessoa;

void saudar(char* nome) {
    printf("Ola ");
    printf("%s", nome);
    
}

int quadrado(int n) {
    return n * n;
    
}

int soma_quadrados(int a, int b) {
    return quadrado(a) + quadrado(b);
    
}

int main() {
    printf("T1 - Soma (10+5):");
    printf("%d", soma(10, 5));
    printf("T2 - Real:");
    printf("%g", pi());
    linha();
    x = 100;
    testar_escopo();
    printf("Global x (deve ser 100):");
    printf("%d", x);
    linha();
    printf("T6 - Fatorial de 5 (120):");
    printf("%d", fatorial(5));
    printf("T7 - Fibonacci de 6 (8):");
    printf("%d", fibonacci(6));
    linha();
    saudar("Pedro");
    printf("T16 - Soma de Quadrados (3^2 + 4^2 = 25):");
    printf("%d", soma_quadrados(3, 4));
    int i;
    i = 0;
    if (i == 0) {
        int tmp;
        tmp = 999;
        printf("Escopo interno SE:");
        printf("%d", tmp);
        
    }
    printf("T26 - Expressao em retorno (15):");
    printf("%d", soma(soma(2, 3), soma(5, 5)));
    printf("FIM DOS TESTES TEMA 3");
    
}
