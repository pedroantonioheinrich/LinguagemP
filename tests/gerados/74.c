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
int notas[3];
} Aluno;

int main() {
    Aluno p;
    p.notas[0] = 7;
    p.notas[1] = 8;
    p.notas[2] = 9;
    double media = (p.notas[0] + p.notas[1] + p.notas[2]) / 3;
    printf("A media do aluno e:");
    printf("%g", media);
    
}
