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
    Aluno turma[2];
    turma[0].nome = "Pedro";
    turma[0].nota = 9.5;
    turma[1].nome = "Linguagem P";
    turma[1].nota = 10.0;
    int i = 0;
    printf("--- Alunos ---");
    while (i < 2) {
        printf("%s", turma[i].nome);
        printf("%g", turma[i].nota);
        i++;
        
    }
    int x = 10;
    x--;
    printf("--- Teste Decremento ---");
    printf("%d", x);
    
}
