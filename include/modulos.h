#ifndef MODULOS_H
#define MODULOS_H

void modulos_resetar(void);
int modulo_resolver(const char* origem, const char* nome_modulo);
int modulo_quantidade(void);
const char* modulo_obter(int indice);
int modulo_quantidade_erros(void);

#endif
