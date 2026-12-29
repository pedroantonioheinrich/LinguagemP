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
int status;
int erro_critico;
} Sistema;

int main() {
    int matriz[2][2];
    Sistema sys;
    int x;
    sys.status = 1;
    sys.erro_critico = 0;
    matriz[0][0] = 10;
    matriz[1][1] = 20;
    x = 50;
    printf("--- Iniciando Suite de Testes V31.0 ---");
    if ((!((sys.erro_critico == 1)))) {
        printf("Teste 1: Sucesso - Negação de igualdade");
        
    }
    if ((!((sys.status == 0))) && x > 40) {
        printf("Teste 2: Sucesso - NAO combinado com E");
        
    }
    if ((!((matriz[0][0] == 0))) || matriz[1][1] == 100) {
        printf("Teste 3: Sucesso - Matriz validada com negação");
        
    }
    printf("Resultado logico complexo (deve ser 1):");
    printf("%d", (!((x < 10))) && (sys.status == 1));
    if ((!((sys.erro_critico == 1 || x == 0)))) {
        printf("Teste 5: Sucesso - Seguranca validada (NAO OU)");
        
    }
    printf("--- Fim dos Testes V31.0 ---");
    
}
