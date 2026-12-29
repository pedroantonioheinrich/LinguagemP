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
    char* nome;
    printf("Qual o seu nome?");
    ler_dados(&nome);
    char* saudacao;
    saudacao = "Ola, ";
    printf("%s", saudacao);
    printf("%s", nome);
    int tam;
    tam = strlen(nome);
    printf("Seu nome tem este numero de letras:");
    printf("%d", tam);
    
}
