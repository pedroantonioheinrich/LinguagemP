#ifndef SERVICOS_H
#define SERVICOS_H

/* Tabela de servicos externos com injecao automatica em blood tests.
 * Nenhum mock manual e necessario: basta 'prover <servico> = <valor>;'.
 */

void lp_servicos_resetar(void);
void lp_teste_iniciar(const char* nome);
void lp_teste_finalizar(void);
void lp_prover_texto(const char* servico, const char* valor);
void lp_prover_inteiro(const char* servico, int valor);
void lp_afirmar(int condicao, const char* expressao, int linha);

/* Nativas tipadas por efeito */
int lp_agora(void);
char* lp_ler_arquivo(const char* caminho);
void lp_escrever_arquivo(const char* caminho, const char* dados);
char* lp_requisitar(const char* url);
int lp_aleatorio(void);

#endif
