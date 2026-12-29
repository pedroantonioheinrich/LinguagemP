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
double saldo;
} Usuario;

int main() {
    Usuario lista[5];
    lista[0].id = 101;
    lista[0].saldo = 50.5;
    printf("%g", lista[0].saldo);
    
}
