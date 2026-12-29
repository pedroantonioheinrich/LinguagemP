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
    printf("--- Teste Versão 1.2 ---");
    printf("Digite a sua idade:");
    int idade = ler_numero();
    printf("Digite o ano atual:");
    int ano = ler_numero();
    if (idade >= 18 && ano > 2020) {
        printf("Acesso permitido: Adulto na era digital.");
        
    }
    else {
        printf("Acesso restrito.");
        
    }
    printf("Contagem regressiva:");
    for (int i = 3; i > 0; i -= 1) {
        printf("%d", i);
        esperar(500);
        
    }
    
}
