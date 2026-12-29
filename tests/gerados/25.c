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
    int i;
    double soma = 0;
    printf("Digite as 3 notas do aluno:");
    for (i = 0; i < 3; i = i + 1) {
        scanf("%d", &p.notas[i]);
        
    }
    for (i = 0; i < 3; i = i + 1) {
        soma = soma + p.notas[i];
        
    }
    double media = soma / 3;
    printf("A media final e:");
    printf("%g", media);
    
}
