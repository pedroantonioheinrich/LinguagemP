#ifndef AST_H
#define AST_H

#include "lexico.h"

typedef enum {
    AST_PROGRAMA,
    AST_BLOCO,
    AST_DECLARACAO,
    AST_ATRIBUICAO,
    AST_RETORNO,
    AST_EXIBIR,
    AST_LER,
    AST_SE,
    AST_ENQUANTO,
    AST_PARA,
    AST_FUNCAO,
    AST_REGISTRO,
    AST_CHAMADA,
    AST_IDENTIFICADOR,
    AST_LITERAL,
    AST_OPERADOR,
    AST_ACESSO
} TipoAst;

typedef struct NoAst {
    TipoAst tipo;
    char nome[128];
    char valor[256];
    TipoToken tipo_token;
    int linha;
    int coluna;
    struct NoAst* primeiro;
    struct NoAst* ultimo;
    struct NoAst* proximo;
} NoAst;

NoAst* ast_criar(TipoAst tipo, const char* nome, const char* valor, int linha, int coluna);
void ast_adicionar(NoAst* pai, NoAst* filho);
void ast_liberar(NoAst* raiz);
NoAst* ast_root(void);
void ast_resetar(void);

#endif
