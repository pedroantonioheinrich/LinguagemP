#ifndef BIBLIOTECA_PADRAO_H
#define BIBLIOTECA_PADRAO_H

#include <stdbool.h>

#define iguais(s1, s2) ((s1) != NULL && (s2) != NULL && strcmp((s1), (s2)) == 0)
#define juntar(destino, origem) strcat((destino), (origem))

void ligar(int pino);
void desligar(int pino);
void esperar(int milissegundos);
void lp_exibir_alerta(const char* mensagem);
double ler_numero(void);
void ler_dados(char* buffer);
size_t tamanho_texto(const char* texto);

#endif
