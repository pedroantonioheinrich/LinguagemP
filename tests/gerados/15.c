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
    char* senha_correta;
    senha_correta = "p123";
    char* tentativa;
    printf("Digite a senha:");
    ler_dados(&tentativa);
    if (iguais(tentativa, senha_correta)) {
        char* msg;
        msg = "Bem-vindo";
        juntar(msg, ", Pedro!");
        printf("%s", msg);
        
    }
    else {
        printf("Senha Incorreta!");
        
    }
    
}
