#include <stdio.h>
#include <string.h>
#include "tradutores.h"
#include "lexico.h"
#include "gerador.h"
#include "semantico.h"

extern Token token_atual;

/**
 * Traduz a definição de um registro (struct) para C.
 * Suporta membros de tipos básicos, vetores e outros registros.
 */
void traduzir_definicao_registro() {
    proximo(); // consome 'registro'
    char nome_reg[256];
    strcpy(nome_reg, token_atual.lexema);
    semantico_definir_registro(nome_reg);
    proximo(); // consome o nome do identificador do registro
    
    // Usamos typedef struct para facilitar a declaração posterior no C
    gerador_escrever_formatado("typedef struct {\n");
    consumir(TOKEN_ABRE_CHAVE, "Esperado '{' para iniciar o corpo do registro");
    
    while (token_atual.tipo != TOKEN_FECHA_CHAVE && token_atual.tipo != TOKEN_EOF) {
        if (token_atual.tipo == TOKEN_NOVA_LINHA) {
            proximo();
            continue;
        }
        formatador_indentar();

        TipoToken tipo_campo = token_atual.tipo;
        char nome_campo[256] = "";
        Token proximo_campo = espiar();
        strcpy(nome_campo, proximo_campo.lexema);
        traduzir_declaracao_variavel();
        semantico_adicionar_campo_ao_reg(nome_reg, nome_campo, tipo_campo);

        // Garante que o membro termine com ';' no C gerado
        gerador_escrever(";\n");

        // ';' e quebras de linha são opcionais entre os campos.
        if (token_atual.tipo == TOKEN_PONTO_VIRGULA) proximo();
        if (token_atual.tipo == TOKEN_NOVA_LINHA) proximo();
    }
    
    consumir(TOKEN_FECHA_CHAVE, "Esperado '}' para fechar o registro");
    
    // Define o nome da struct no final para fechar o typedef
    gerador_escrever_formatado("} %s;\n\n", nome_reg);
}