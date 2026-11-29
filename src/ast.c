#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

static NoAst* raiz_ast = NULL;

NoAst* ast_criar(TipoAst tipo, const char* nome, const char* valor, int linha, int coluna) {
    NoAst* no = (NoAst*)calloc(1, sizeof(NoAst));
    if (!no) return NULL;

    no->tipo = tipo;
    no->linha = linha;
    no->coluna = coluna;
    no->tipo_token = TOKEN_ERRO;

    if (nome) {
        snprintf(no->nome, sizeof(no->nome), "%s", nome);
    }
    if (valor) {
        snprintf(no->valor, sizeof(no->valor), "%s", valor);
    }

    if (!raiz_ast && tipo == AST_PROGRAMA) raiz_ast = no;
    return no;
}

void ast_adicionar(NoAst* pai, NoAst* filho) {
    if (!pai || !filho) return;

    if (!pai->primeiro) {
        pai->primeiro = filho;
    } else {
        pai->ultimo->proximo = filho;
    }
    pai->ultimo = filho;
}

void ast_liberar(NoAst* raiz) {
    if (!raiz) return;

    NoAst* filho = raiz->primeiro;
    while (filho) {
        NoAst* proximo = filho->proximo;
        ast_liberar(filho);
        filho = proximo;
    }
    free(raiz);

    if (raiz == raiz_ast) raiz_ast = NULL;
}

NoAst* ast_root(void) {
    return raiz_ast;
}

void ast_resetar(void) {
    if (raiz_ast) ast_liberar(raiz_ast);
    raiz_ast = ast_criar(AST_PROGRAMA, NULL, NULL, 1, 1);
}
