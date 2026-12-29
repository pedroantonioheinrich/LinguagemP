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
    printf("Digite seu nome completo:");
    ler_dados(&nome);
    printf("Ola:");
    printf("%s", nome);
    
}
