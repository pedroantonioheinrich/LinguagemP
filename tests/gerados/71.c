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
    int v[5];
    v[0] = 10;
    v[1] = 20;
    v[2] = v[0] + v[1];
    printf("%d", v[0]);
    printf("%d", v[2]);
    double precos[3];
    precos[0] = 1.5;
    precos[1] = 2.5;
    printf("%g", precos[0] + precos[1]);
    int i;
    for (i = 0; i <= 3; i++) {
        v[i] = i * 10;
        
    }
    printf("%d", v[2]);
    int matriz[2][2];
    matriz[0][0] = 1;
    matriz[0][1] = 2;
    matriz[1][0] = 3;
    matriz[1][1] = 4;
    printf("%d", matriz[0][0]);
    printf("%d", matriz[1][1]);
    int soma;
    soma = matriz[0][0] + matriz[1][1];
    printf("%d", soma);
    matriz[0][0]++;
    printf("%d", matriz[0][0]);
    int cubo[2][2][2];
    cubo[1][1][1] = 99;
    printf("%d", cubo[1][1][1]);
    char* nome;
    nome = "Pedro";
    printf("%s", nome);
    char* sobrenome;
    sobrenome = "Silva";
    printf("%s", sobrenome);
    char* copia;
    copia = nome;
    printf("%s", copia);
    char* lista[2];
    lista[0] = "Linguagem";
    lista[1] = "P";
    printf("%s", lista[0]);
    printf("%s", lista[1]);
    char* tabela[2][2];
    tabela[0][0] = "A1";
    tabela[1][1] = "B2";
    printf("%s", tabela[0][0]);
    printf("%s", tabela[1][1]);
    int final;
    final = 100;
    v[0] = final;
    printf("%d", v[0]);
    printf("Fim dos Testes");
    
}
