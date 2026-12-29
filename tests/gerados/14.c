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
int idade;
} Pessoa;

int main() {
    Pessoa p;
    printf("Digite o seu nome:");
    ler_dados(&p.nome);
    printf("Digite a sua idade:");
    scanf("%d", &p.idade);
    printf("Ola!");
    printf("%s", p.nome);
    printf("Sua idade eh:");
    printf("%d", p.idade);
    
}
