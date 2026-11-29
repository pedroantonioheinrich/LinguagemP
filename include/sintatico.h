#ifndef SINTATICO_H
#define SINTATICO_H

#include "lexico.h"

// Inicia a análise gramatical. Retorna 0 sem erros semanticos/sintaticos conhecidos.
int analisar(FILE* arquivo);
void sintatico_definir_fonte(const char* caminho);

#endif