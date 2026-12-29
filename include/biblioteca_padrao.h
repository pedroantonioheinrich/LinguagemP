#ifndef BIBLIOTECA_PADRAO_H
#define BIBLIOTECA_PADRAO_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#define iguais(s1, s2) ((s1) != NULL && (s2) != NULL && strcmp((s1), (s2)) == 0)
/* Concatenacao segura: aloca um novo buffer e atualiza o ponteiro destino. */
#define juntar(destino, origem) ((destino) = lp_juntar((destino), (origem)))

char* lp_juntar(const char* destino, const char* origem);

void ligar(int pino);
void desligar(int pino);
void esperar(int milissegundos);
void lp_exibir_alerta(const char* mensagem);
double ler_numero(void);
void ler_dados(char** destino);
size_t tamanho_texto(const char* texto);

/* Matematica e conversoes */
int valor_absoluto(int n);
double raiz(double x);
double potencia(double base, int expoente);
int arredondar(double x);
char* inteiro_para_cadeia(int n);
char* real_para_cadeia(double x);

/* Verificacao de tipos de refinamento em tempo de execução */
void lp_verificar_refinamento(double valor, double minimo, double maximo,
                             const char* nome, int linha);

#endif
