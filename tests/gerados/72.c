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
int id;
char* apelido;
double saldo;
} Usuario;

typedef struct {
char* razao_social;
int funcionarios;
} Empresa;

int main() {
    int contador = 100;
    char* saudacao = "Bem-vindo ao sistema P";
    double pi = 3.1415;
    Usuario u;
    Empresa e;
    u.id = 1;
    u.apelido = "dev_pedro";
    u.saldo = 1550.75;
    e.razao_social = "Tech Solutions P";
    e.funcionarios = 50;
    printf("%s", saudacao);
    printf("--- Dados do Usuario ---");
    printf("%d", u.id);
    printf("%s", u.apelido);
    printf("%g", u.saldo);
    printf("--- Dados da Empresa ---");
    printf("%s", e.razao_social);
    printf("%d", e.funcionarios);
    int dobro;
    dobro = contador * 2;
    printf("%d", dobro);
    
}
