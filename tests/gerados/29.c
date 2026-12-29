#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

typedef struct {
char* nome;
double preco;
} Produto;

int main() {
    char* usuario;
    int idade;
    double altura;
    printf("--- TESTE 1: ENTRADA DE DADOS ---");
    printf("Digite seu nome:");
    ler_dados(&usuario);
    printf("Digite sua idade:");
    scanf("%d", &idade);
    printf("--- TESTE 2: DECISAO ---");
    if (idade >= 18) {
        printf("Voce e maior de idade.");
        
    }
    else {
        printf("Voce e menor de idade.");
        
    }
    int a;
    int b;
    int calculo;
    a = 10;
    b = 5;
    calculo = (a + b) * 2 / 5;
    printf("--- TESTE 3: MATEMATICA ---");
    printf("O resultado de (10+5)*2/5 deve ser 6. Calculado:");
    printf("%d", calculo);
    Produto p1;
    printf("--- TESTE 4: REGISTROS ---");
    p1.nome = "Teclado";
    p1.preco = 150.50;
    printf("%s", p1.nome);
    printf("%g", p1.preco);
    int i;
    printf("--- TESTE 5: LOOP PARA ---");
    for (i = 1; i <= 4; i++) {
        printf("Repeticao numero:");
        printf("%d", i);
        
    }
    printf("--- FIM DOS TESTES ---");
    
}
