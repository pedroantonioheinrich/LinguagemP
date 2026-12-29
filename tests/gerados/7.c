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
    int opcao;
    opcao = 2;
    switch (opcao) {
case 1:
printf("Opcao um selecionada");
    case 2:
printf("Opcao dois selecionada");
    default:
printf("Opcao invalida");
    }

}
