#ifndef MODULOS_H
#define MODULOS_H

void modulos_resetar(void);
int modulo_resolver(const char* origem, const char* nome_modulo);
int modulo_quantidade(void);
const char* modulo_obter(int indice);
int modulo_quantidade_erros(void);
int modulo_esta_processando(const char* caminho);
void modulo_marcar_processando(const char* caminho);
void modulo_desmarcar_processando(const char* caminho);

#endif
