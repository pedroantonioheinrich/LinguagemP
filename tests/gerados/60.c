#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

void verificar_status(double temp) {
    if (temp >= 40.0) {
        printf("ALERTA: Superaquecimento!");
        
    }
    else {
        if (temp < 10.0) {
            printf("ALERTA: Temperatura muito baixa!");
            
        }
        else {
            printf("Temperatura normal.");
            
        }
        
    }
    
}

double ajustar_sensor(double valor, double fator) {
    return valor * fator;
    
}

int main() {
    printf("--- Sistema de Monitoramento V1.5 ---");
    double temperatura = 25.0;
    double fator_correcao = 1.2;
    int contador = 0;
    printf("Iniciando loop de aquecimento...");
    while (contador < 5) {
        printf("Leitura atual:");
        printf("%g", temperatura);
        verificar_status(temperatura);
        temperatura = ajustar_sensor(temperatura, fator_correcao);
        contador = contador + 1;
        
    }
    printf("Monitoramento finalizado.");
    
}
