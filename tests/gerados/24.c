#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"


// --- Modulo: tests/utils.lp ---
void exibir_alerta(char* mensagem) {
    printf("ALERTA:");
    printf("%s", mensagem);
    
}

int main() {
    exibir_alerta("Sistema Iniciado!");
    
}
