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
double nota;
} Aluno;

int main() {
    Aluno p;
    int i;
    p.nome = "Pedro";
    p.nota = 10.0;
    printf("Dados do Aluno:");
    printf("%s", p.nome);
    printf("%g", p.nota);
    printf("Contagem de verificacao:");
    for (i = 1; i <= 4; i++) {
        printf("%d", i);
        
    }
    
}
