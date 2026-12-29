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

typedef struct {
int id;
char* nome;
double saldo;
} Usuario;

int somar(int a, int b) {
    return a + b;
    
}

double aplicar_taxa(double valor) {
    return valor * 1.10;
    
}

char* obter_status(double saldo) {
    if (saldo > 0) {
        return "Positivo";
        
    }
    else {
        return "Negativo";
        
    }
    
}

int main() {
    int x = 10;
    int y = 20;
    double pi = 3.1415;
    char* saudacao = "Ola Compilador!";
    int resultado = somar(x, y);
    printf("--- Teste Matematica ---");
    printf("%d", resultado);
    exibir_alerta("Teste de Modulo OK");
    Usuario p1;
    p1.id = 1;
    p1.nome = "Pedro";
    p1.saldo = 150.50;
    printf("--- Teste Registro ---");
    printf("%s", p1.nome);
    printf("%g", p1.saldo);
    printf("--- Teste Condicional ---");
    if (p1.saldo > 100) {
        printf("Saldo Rico");
        
    }
    else {
        printf("Saldo Pobre");
        
    }
    char* nome1 = "Linguagem";
    char* nome2 = " P";
    juntar(nome1, nome2);
    printf("--- Teste String ---");
    printf("%s", nome1);
    if (iguais(nome1, "Linguagem P")) {
        printf("Comparacao String: OK");
        
    }
    double novo_saldo = aplicar_taxa(p1.saldo);
    printf("--- Teste Saldo com Taxa ---");
    printf("%g", novo_saldo);
    char* status = obter_status(novo_saldo);
    printf("Status Atual:");
    printf("%s", status);
    int contador = 1;
    printf("--- Teste Loop ---");
    while (contador <= 3) {
        printf("%d", contador);
        contador = contador + 1;
        
    }
    printf("--- FIM DOS TESTES ---");
    
}
