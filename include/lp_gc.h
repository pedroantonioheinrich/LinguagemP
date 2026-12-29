#ifndef LP_GC_H
#define LP_GC_H

#include <stddef.h>

/* Coletor de lixo conservativo (mark-and-sweep) da Linguagem P.
 * Nenhum codigo P precisa de free/delete/lifetimes/blocos unsafe.
 * Toda alocacao de heap feita pela biblioteca padrao passa por aqui.
 */

void lp_gc_iniciar(void);
void lp_gc_finalizar(void);
void* lp_gc_alocar(size_t bytes);
char* lp_gc_duplicar_texto(const char* texto);
char* lp_gc_concatenar_texto(const char* a, const char* b);
void lp_gc_coletar(void);
void lp_gc_registrar_raiz(void** endereco);
size_t lp_gc_bytes_vivos(void);
size_t lp_gc_quantidade_colecoes(void);

#endif
