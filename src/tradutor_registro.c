#include <stdio.h>
#include <string.h>
#include "tradutores.h"
#include "lexico.h"
#include "gerador.h"
#include "semantico.h"

extern Token token_atual;

/**
 * Traduz a definicao de um registro (struct) para C.
 * Suporta membros de tipos basicos, vetores, ponteiros e outros registros.
 */
void traduzir_definicao_registro() {
    proximo(); /* consome 'registro' */
    char nome_reg[256];
    strncpy(nome_reg, token_atual.lexema, sizeof(nome_reg) - 1);
    nome_reg[sizeof(nome_reg) - 1] = '\0';
    semantico_definir_registro(nome_reg);
    proximo(); /* consome o nome do registro */

    gerador_escrever_formatado("typedef struct {\n");
    consumir(TOKEN_ABRE_CHAVE, "Esperado '{' para iniciar o corpo do registro");

    while (token_atual.tipo != TOKEN_FECHA_CHAVE && token_atual.tipo != TOKEN_EOF) {
        if (token_atual.tipo == TOKEN_NOVA_LINHA) {
            proximo();
            continue;
        }
        if (token_atual.tipo == TOKEN_PONTO_VIRGULA) {
            proximo();
            continue;
        }
        formatador_indentar();

        char nome_campo[256] = "";
        Token proximo_campo = espiar();
        strncpy(nome_campo, proximo_campo.lexema, sizeof(nome_campo) - 1);
        TipoInfo tipo_campo = traduzir_declaracao_variavel_opcao(0, 0);
        semantico_adicionar_info_campo_ao_reg(nome_reg, nome_campo, tipo_campo);

        gerador_escrever(";\n");
        if (token_atual.tipo == TOKEN_PONTO_VIRGULA) proximo();
        if (token_atual.tipo == TOKEN_NOVA_LINHA) proximo();
    }

    consumir(TOKEN_FECHA_CHAVE, "Esperado '}' para fechar o registro");
    gerador_escrever_formatado("} %s;\n\n", nome_reg);
}
