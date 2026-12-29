#include <stdio.h>
#include <string.h>
#include "tradutores.h"
#include "lexico.h"
#include "gerador.h"
#include "sintatico.h"
#include "semantico.h"
#include "efeitos.h"

extern Token token_atual;
extern int linha_atual;
extern int coluna_atual;

static TipoInfo tipo_retorno_ou_param(TipoToken tk, int* consumiu) {
    *consumiu = 1;
    switch (tk) {
        case TOKEN_INTEIRO: return semantico_tipo_inteiro();
        case TOKEN_REAL: return semantico_tipo_real();
        case TOKEN_CADEIA: return semantico_tipo_cadeia();
        case TOKEN_LOGICO: return semantico_tipo_logico();
        case TOKEN_VAZIO: return semantico_tipo_primitivo(TOKEN_VAZIO);
        default: *consumiu = 0; return semantico_tipo_erro();
    }
}

void traduzir_declaracao_funcao() {
    int linha = token_atual.linha;
    proximo(); /* consome 'funcao' */

    char tipo_c[64];
    char nome_funcao[256];
    FuncaoInfo info;
    memset(&info, 0, sizeof(info));
    info.linha = linha;

    int consumiu = 0;
    TipoInfo tipo_ret = tipo_retorno_ou_param(token_atual.tipo, &consumiu);

    if (consumiu || (token_atual.tipo == TOKEN_IDENTIFICADOR && espiar().tipo == TOKEN_IDENTIFICADOR)) {
        if (consumiu) {
            strcpy(tipo_c, tipo_ret.tipo == TOKEN_INTEIRO ? "int" :
                           tipo_ret.tipo == TOKEN_REAL ? "double" :
                           tipo_ret.tipo == TOKEN_CADEIA ? "char*" :
                           tipo_ret.tipo == TOKEN_LOGICO ? "bool" : "void");
        } else {
            strncpy(tipo_c, token_atual.lexema, sizeof(tipo_c) - 1);
            tipo_c[sizeof(tipo_c) - 1] = '\0';
            if (!semantico_existe_registro(tipo_c)) {
                semantico_erro(linha, coluna_atual, "SEM013",
                               "tipo de retorno '%s' nao foi declarado", tipo_c);
            }
            tipo_ret.tipo = TOKEN_REGISTRO;
            strncpy(tipo_ret.tipo_registro, tipo_c, sizeof(tipo_ret.tipo_registro) - 1);
        }
        proximo(); /* consome tipo */
        traduzir_refinamento_opcional(&tipo_ret);
        while (token_atual.tipo == TOKEN_ASTERISCO) {
            strcat(tipo_c, "*");
            tipo_ret.nivel_ponteiro++;
            proximo();
        }
        strcpy(nome_funcao, token_atual.lexema);
        proximo(); /* consome nome */
    } else {
        strcpy(tipo_c, "void");
        tipo_ret = semantico_tipo_primitivo(TOKEN_VAZIO);
        strcpy(nome_funcao, token_atual.lexema);
        proximo();
    }

    strncpy(info.nome, nome_funcao, sizeof(info.nome) - 1);
    info.retorno = tipo_ret;
    semantico_registrar_funcao(info);
    semantico_entrar_escopo(); /* escopo dos parametros */
    semantico_iniciar_funcao(nome_funcao);

    gerador_escrever_formatado("%s %s(", tipo_c, nome_funcao);
    consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos nome da funcao");

    while (token_atual.tipo != TOKEN_FECHA_PARENTESES && token_atual.tipo != TOKEN_EOF) {
        int linha_param = token_atual.linha;
        char tipo_p[64];
        TipoInfo tipo_param = tipo_retorno_ou_param(token_atual.tipo, &consumiu);

        if (consumiu) {
            traduzir_refinamento_opcional(&tipo_param);
            strcpy(tipo_p, tipo_param.tipo == TOKEN_INTEIRO ? "int" :
                           tipo_param.tipo == TOKEN_REAL ? "double" :
                           tipo_param.tipo == TOKEN_CADEIA ? "char*" :
                           tipo_param.tipo == TOKEN_LOGICO ? "bool" : "void");
            proximo();
        } else if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
            strncpy(tipo_p, token_atual.lexema, sizeof(tipo_p) - 1);
            tipo_p[sizeof(tipo_p) - 1] = '\0';
            if (!semantico_existe_registro(tipo_p)) {
                semantico_erro(linha_param, coluna_atual, "SEM013",
                               "tipo de parametro '%s' nao foi declarado", tipo_p);
            }
            tipo_param.tipo = TOKEN_REGISTRO;
            strncpy(tipo_param.tipo_registro, tipo_p, sizeof(tipo_param.tipo_registro) - 1);
            proximo();
        } else {
            strcpy(tipo_p, "int");
            tipo_param = semantico_tipo_inteiro();
            semantico_erro(linha_param, coluna_atual, "SEM013", "tipo de parametro ausente");
        }

        while (token_atual.tipo == TOKEN_ASTERISCO) {
            strcat(tipo_p, "*");
            tipo_param.nivel_ponteiro++;
            proximo();
        }

        char nome_param[256];
        strcpy(nome_param, token_atual.lexema);
        gerador_escrever_formatado("%s %s", tipo_p, nome_param);
        consumir(TOKEN_IDENTIFICADOR, "Esperado nome do parametro");
        semantico_declarar(nome_param, tipo_param, linha_param);
        if (info.n_params < 16) {
            /* atualiza assinatura na tabela de funcoes */
            extern FuncaoInfo* semantico_obter_funcao_mutavel(const char* nome);
            FuncaoInfo* f = semantico_obter_funcao_mutavel(nome_funcao);
            if (f && f->n_params < 16) f->params[f->n_params++] = tipo_param;
        }

        if (token_atual.tipo == TOKEN_VIRGULA) {
            gerador_escrever(", ");
            proximo();
        }
    }

    gerador_escrever(") ");
    consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos parametros");

    if (token_atual.tipo == TOKEN_EFEITOS) {
        int linha_efeitos = token_atual.linha;
        proximo();
        unsigned mascara = 0;
        while (1) {
            if (token_atual.tipo != TOKEN_IDENTIFICADOR) {
                semantico_erro(linha_efeitos, coluna_atual, "EFX002",
                               "nome de efeito esperado apos 'efeitos'");
                break;
            }
            unsigned efeito = efeitos_do_nome(token_atual.lexema);
            if (!efeito) {
                semantico_erro(token_atual.linha, coluna_atual, "EFX002",
                               "efeito '%s' desconhecido (use io, fs, rede, relogio, hardware ou aleatorio)",
                               token_atual.lexema);
            } else {
                mascara |= efeito;
            }
            proximo();
            if (token_atual.tipo == TOKEN_VIRGULA) { proximo(); continue; }
            break;
        }
        FuncaoInfo* f = semantico_obter_funcao_mutavel(nome_funcao);
        if (f) f->efeitos = mascara;
        semantico_efeitos_declarar(mascara);
    }

    bloco();
    gerador_escrever("\n");
    semantico_sair_escopo();
    semantico_finalizar_funcao();
}
