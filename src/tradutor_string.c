#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tradutores.h"
#include "lexico.h"
#include "gerador.h"
#include "semantico.h"

extern Token token_atual;

void traduzir_literal_cadeia(const char* texto) {
    gerador_escrever("\"");
    gerador_escrever(texto);
    gerador_escrever("\"");
}

static const char* formato_para_tipo(TipoInfo info) {
    if (info.nivel_ponteiro > 0 || info.dimensoes > 0) return "%s";
    switch (info.tipo) {
        case TOKEN_INTEIRO: return "%d";
        case TOKEN_CADEIA: return "%s";
        case TOKEN_LOGICO: return "%d";
        case TOKEN_REAL: return "%g";
        default: return "%g";
    }
}

void traduzir_comando_exibir() {
    proximo(); /* consome 'exibir' */
    consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos exibir");

    if (token_atual.tipo == TOKEN_VALOR_CADEIA) {
        gerador_escrever("printf(");
        traduzir_literal_cadeia(token_atual.lexema);
        proximo();
        gerador_escrever(")");
        consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos exibir");
        return;
    }

    gerador_iniciar_captura();
    TipoInfo tipo = traduzir_expressao_tipada(TOKEN_FECHA_PARENTESES);
    char* expressao = gerador_finalizar_captura();

    gerador_escrever_formatado("printf(\"%s\", %s)", formato_para_tipo(tipo),
                               expressao ? expressao : "");
    free(expressao);
    consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos exibir");
}
