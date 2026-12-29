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
    char* frase;
    frase = "Linguagem";
    char* espaco;
    espaco = " ";
    char* complemento;
    complemento = "P e poderosa!";
    juntar(frase, espaco);
    juntar(frase, complemento);
    printf("%s", frase);
    
}
