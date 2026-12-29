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
    p.nome = "Pedro";
    p.idade = 25;
    printf("%s", p.nome);
    
}
