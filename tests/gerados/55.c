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
bool ativo;
} Usuario;

void atualizar_saldo(Usuario* u, double valor) {
    u->saldo = u->saldo + valor;
    (*u).id = 10;
    
}

int main() {
    int x = 500;
    int* ptr = &x;
    *ptr = 1000;
    printf("Valor de x via ponteiro (1000):");
    printf("%d", x);
    Usuario user1;
    user1.id = 1;
    user1.saldo = 150.50;
    user1.ativo = 1;
    atualizar_saldo(&user1, 50.0);
    printf("Novo Saldo (deve ser 200.5):");
    printf("%g", user1.saldo);
    printf("Novo ID (deve ser 10):");
    printf("%d", user1.id);
    
}
