#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

void exibir_alerta(char* texto) {
    printf("--- ALERTA ---");
    printf("%s", texto);
    printf("--------------");
    
}

