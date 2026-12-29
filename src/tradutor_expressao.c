#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tradutores.h"
#include "lexico.h"
#include "gerador.h"
#include "semantico.h"
#include <ctype.h>

extern Token token_atual;
extern int linha_atual;
extern int coluna_atual;

#define MAX_VAL 128
#define MAX_OP 128

static int precedencia(TipoToken op) {
    switch (op) {
        case TOKEN_ATRIBUICAO:
        case TOKEN_MAIS_IGUAL:
        case TOKEN_MENOS_IGUAL:
        case TOKEN_ASTERISCO_IGUAL:
        case TOKEN_BARRA_IGUAL:
        case TOKEN_PERCENTUAL_IGUAL: return 0;
        case TOKEN_OU_LOGICO: return 1;
        case TOKEN_E_LOGICO: return 2;
        case TOKEN_IGUAL_IGUAL:
        case TOKEN_DIFERENTE: return 3;
        case TOKEN_MENOR:
        case TOKEN_MAIOR:
        case TOKEN_MENOR_IGUAL:
        case TOKEN_MAIOR_IGUAL: return 4;
        case TOKEN_MAIS:
        case TOKEN_MENOS: return 5;
        case TOKEN_ASTERISCO:
        case TOKEN_BARRA:
        case TOKEN_PERCENTUAL: return 6;
        default: return -1;
    }
}

void traduzir_operador(TipoToken tipo) {
    switch (tipo) {
        case TOKEN_MAIS:          gerador_escrever(" + "); break;
        case TOKEN_MENOS:         gerador_escrever(" - "); break;
        case TOKEN_ASTERISCO:     gerador_escrever(" * "); break;
        case TOKEN_BARRA:         gerador_escrever(" / "); break;
        case TOKEN_PERCENTUAL:    gerador_escrever(" % "); break;
        case TOKEN_IGUAL_IGUAL:   gerador_escrever(" == "); break;
        case TOKEN_DIFERENTE:     gerador_escrever(" != "); break;
        case TOKEN_MENOR:         gerador_escrever(" < "); break;
        case TOKEN_MAIOR:         gerador_escrever(" > "); break;
        case TOKEN_MENOR_IGUAL:   gerador_escrever(" <= "); break;
        case TOKEN_MAIOR_IGUAL:   gerador_escrever(" >= "); break;
        case TOKEN_E_LOGICO:      gerador_escrever(" && "); break;
        case TOKEN_OU_LOGICO:     gerador_escrever(" || "); break;
        case TOKEN_NAO_LOGICO:    gerador_escrever("!"); break;
        case TOKEN_ATRIBUICAO:    gerador_escrever(" = "); break;
        case TOKEN_SETA:          gerador_escrever("->"); break;
        case TOKEN_PONTO:         gerador_escrever("."); break;
        case TOKEN_MAIS_MAIS:     gerador_escrever("++"); break;
        case TOKEN_MENOS_MENOS:   gerador_escrever("--"); break;
        case TOKEN_MAIS_IGUAL:    gerador_escrever(" += "); break;
        case TOKEN_MENOS_IGUAL:   gerador_escrever(" -= "); break;
        case TOKEN_ASTERISCO_IGUAL:gerador_escrever(" *= "); break;
        case TOKEN_BARRA_IGUAL:   gerador_escrever(" /= "); break;
        case TOKEN_PERCENTUAL_IGUAL:gerador_escrever(" %= "); break;
        default: break;
    }
}

TipoInfo traduzir_chamada_funcao(const char* nome, int linha) {
    gerador_escrever("(");
    proximo(); /* consome '(' */

    TipoInfo tipos[16];
    int quantidade = 0;

    if (token_atual.tipo != TOKEN_FECHA_PARENTESES) {
        traduzir_argumento_funcao(&quantidade, tipos);
        while (token_atual.tipo == TOKEN_VIRGULA) {
            gerador_escrever(", ");
            proximo();
            traduzir_argumento_funcao(&quantidade, tipos);
        }
    }
    gerador_escrever(")");
    consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos argumentos da funcao");

    const char* nome_efetivo = nome;
    if (strcmp(nome, "exibir_alerta") == 0 && !semantico_existe_funcao("exibir_alerta") &&
        semantico_existe_funcao("lp_exibir_alerta") == 0 && semantico_existe_nome("exibir_alerta") == 0) {
        nome_efetivo = "lp_exibir_alerta";
    }
    return semantico_validar_chamada(nome_efetivo, quantidade, tipos, linha);
}

void traduzir_argumento_funcao(int* quantidade, TipoInfo* tipos) {
    TipoInfo tipo = traduzir_expressao_tipada(TOKEN_VIRGULA);
    if (*quantidade < 16) tipos[(*quantidade)++] = tipo;
    else semantico_erro(token_atual.linha, coluna_atual, "SEM008", "limite de argumentos excedido");
}

static void traduzir_expressao_interna(TipoToken limitador, int parar_em_logico) {
    int marco = semantico_expr_marcar();
    TipoInfo vals[MAX_VAL];
    TipoToken ops[MAX_OP];
    int nv = 0, no = 0;
    int unario_endereco = 0;
    int esperando_operando = 1;
    int linha_operador = linha_atual;

    #define EMPILHAR_VALOR(t) do { if (nv < MAX_VAL) vals[nv++] = (t); esperando_operando = 0; } while (0)
    #define REDUZIR() do { \
        if (no > 0 && nv >= 2) { \
            TipoToken op = ops[--no]; \
            TipoInfo dir = vals[--nv]; \
            TipoInfo esq = vals[--nv]; \
            TipoInfo res; \
            if (op == TOKEN_ATRIBUICAO || op == TOKEN_MAIS_IGUAL || op == TOKEN_MENOS_IGUAL || \
                op == TOKEN_ASTERISCO_IGUAL || op == TOKEN_BARRA_IGUAL || op == TOKEN_PERCENTUAL_IGUAL) { \
                if (!semantico_tipos_compativeis(esq, dir, 1)) \
                    semantico_erro(linha_operador, 0, "SEM012", "atribuicao incompativel: %s = %s", \
                                   semantico_tipo_para_texto(esq), semantico_tipo_para_texto(dir)); \
                res = esq; \
            } else { \
                res = semantico_inferir_operacao(esq, dir, op, linha_operador); \
            } \
            EMPILHAR_VALOR(res); \
        } else if (no > 0) { no--; } \
    } while (0)

    while (token_atual.tipo != limitador &&
           token_atual.tipo != TOKEN_EOF &&
           token_atual.tipo != TOKEN_ATE &&
           token_atual.tipo != TOKEN_PONTO_VIRGULA &&
           token_atual.tipo != TOKEN_NOVA_LINHA &&
           !(limitador != TOKEN_VIRGULA && token_atual.tipo == TOKEN_VIRGULA) &&
           !(parar_em_logico && !esperando_operando &&
             (token_atual.tipo == TOKEN_E_LOGICO || token_atual.tipo == TOKEN_OU_LOGICO ||
              (token_atual.tipo == TOKEN_IDENTIFICADOR &&
               (strcmp(token_atual.lexema, "e") == 0 || strcmp(token_atual.lexema, "E") == 0 ||
                strcmp(token_atual.lexema, "ou") == 0 || strcmp(token_atual.lexema, "OU") == 0))))) {

        linha_operador = token_atual.linha;

        if (token_atual.tipo == TOKEN_ASTERISCO) {
            if (!esperando_operando) {
                /* operador binario de multiplicacao */
                while (no > 0 && precedencia(ops[no - 1]) >= 6) REDUZIR();
                traduzir_operador(TOKEN_ASTERISCO);
                ops[no++] = TOKEN_ASTERISCO;
                proximo();
                esperando_operando = 1;
                continue;
            }
            int niveis = 1;
            proximo();
            while (token_atual.tipo == TOKEN_ASTERISCO) { niveis++; proximo(); }
            if (token_atual.tipo == TOKEN_E_COMERCIAL) {
                /* *&variavel: desreferencia de endereco -> tipo da variavel */
                proximo();
                char nome[256];
                int linha = token_atual.linha;
                strcpy(nome, token_atual.lexema);
                semantico_validar_identificador(nome, linha);
                gerador_escrever_formatado("*&%s", nome);
                proximo();
                EMPILHAR_VALOR(semantico_obter_info(nome));
                esperando_operando = 0;
                continue;
            }
            if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
                char nome[256];
                int linha = token_atual.linha;
                strcpy(nome, token_atual.lexema);
                proximo();
                semantico_validar_identificador(nome, linha);
                char estrelas[8];
                estrelas[0] = '\0';
                for (int i = 0; i < niveis && i < 7; i++) strcat(estrelas, "*");
                TipoInfo info = semantico_obter_info(nome);
                info.nivel_ponteiro = info.nivel_ponteiro > niveis ? info.nivel_ponteiro - niveis : 0;
                if (token_atual.tipo == TOKEN_PONTO || token_atual.tipo == TOKEN_SETA) {
                    int seta = (token_atual.tipo == TOKEN_SETA);
                    int linha_campo = token_atual.linha;
                    if (seta) gerador_escrever_formatado("%s%s->", estrelas, nome);
                    else gerador_escrever_formatado("(*%s).", nome);
                    proximo();
                    char campo[256];
                    strcpy(campo, token_atual.lexema);
                    gerador_escrever(campo);
                    proximo();
                    if (info.tipo == TOKEN_REGISTRO && info.tipo_registro[0]) {
                        info = semantico_validar_campo_registro(info.tipo_registro, campo, linha_campo);
                    } else {
                        semantico_erro(linha_campo, coluna_atual, "SEM005",
                                       "acesso a campo '%s' exige ponteiro para registro", campo);
                        info = semantico_tipo_erro();
                    }
                } else {
                    gerador_escrever_formatado("%s%s", estrelas, nome);
                }
                EMPILHAR_VALOR(info);
                esperando_operando = 0;
                continue;
            }
            gerador_escrever("*");
            TipoInfo alvo = semantico_tipo_erro();
            EMPILHAR_VALOR(alvo);
            esperando_operando = 1;
            continue;
        }
        if (token_atual.tipo == TOKEN_E_COMERCIAL) {
            gerador_escrever("&");
            proximo();
            unario_endereco = 1;
            esperando_operando = 1;
            continue;
        }
        if (token_atual.tipo == TOKEN_NAO_LOGICO) {
            proximo();
            gerador_iniciar_captura();
            int submarco = semantico_expr_marcar();
            traduzir_expressao_interna(limitador, 1);
            semantico_expr_resultado_desde(submarco);
            char* sub = gerador_finalizar_captura();
            gerador_escrever_formatado("(!(%s))", sub ? sub : "");
            free(sub);
            EMPILHAR_VALOR(semantico_tipo_logico());
            continue;
        }
        if (token_atual.tipo == TOKEN_MENOS && esperando_operando) {
            gerador_escrever(" - ");
            proximo();
            continue;
        }
        if (token_atual.tipo == TOKEN_VIRGULA) {
            gerador_escrever(", ");
            proximo();
            continue;
        }

        switch (token_atual.tipo) {
            case TOKEN_VALOR_INTEIRO:
            case TOKEN_VALOR_REAL: {
                TipoInfo t = token_atual.tipo == TOKEN_VALOR_INTEIRO
                    ? semantico_tipo_inteiro() : semantico_tipo_real();
                gerador_escrever(token_atual.lexema);
                proximo();
                EMPILHAR_VALOR(t);
                break;
            }

            case TOKEN_VALOR_CADEIA:
                gerador_escrever("\"");
                gerador_escrever(token_atual.lexema);
                gerador_escrever("\"");
                proximo();
                EMPILHAR_VALOR(semantico_tipo_cadeia());
                break;

            case TOKEN_LER: {
                proximo();
                consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos ler");
                if (token_atual.tipo == TOKEN_FECHA_PARENTESES) {
                    gerador_escrever("ler_numero()");
                    EMPILHAR_VALOR(semantico_tipo_real());
                } else if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
                    char nome_var[256];
                    int linha = token_atual.linha;
                    strcpy(nome_var, token_atual.lexema);
                    semantico_validar_identificador(nome_var, linha);
                    TipoInfo info = semantico_obter_info(nome_var);
                    if (info.tipo == TOKEN_INTEIRO) {
                        gerador_escrever_formatado("scanf(\"%%d\", &%s)", nome_var);
                    } else {
                        gerador_escrever_formatado("ler_dados(&%s)", nome_var);
                        info = semantico_tipo_cadeia();
                    }
                    proximo();
                    EMPILHAR_VALOR(info);
                } else {
                    /* ler(2) ou ler(<argumento literal>): compatibilidade legada */
                    gerador_escrever("ler_numero()");
                    while (token_atual.tipo != TOKEN_FECHA_PARENTESES && token_atual.tipo != TOKEN_EOF)
                        proximo();
                    EMPILHAR_VALOR(semantico_tipo_real());
                }
                consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos ler");
                break;
            }

            case TOKEN_IDENTIFICADOR: {
                char nome[256];
                int linha = token_atual.linha;
                strcpy(nome, token_atual.lexema);
                proximo();

                if ((strcmp(nome, "E") == 0 || strcmp(nome, "e") == 0) &&
                    !esperando_operando &&
                    token_atual.tipo != TOKEN_PONTO && token_atual.tipo != TOKEN_SETA &&
                    token_atual.tipo != TOKEN_ABRE_COLCHETE) {
                    gerador_escrever(" && ");
                    while (no > 0 && precedencia(ops[no - 1]) >= 2) REDUZIR();
                    ops[no++] = TOKEN_E_LOGICO;
                    esperando_operando = 1;
                    break;
                }
                if (strcmp(nome, "esperar") == 0 && token_atual.tipo == TOKEN_ABRE_PARENTESES) {
                    gerador_escrever("usleep(");
                    proximo();
                    TipoInfo arg = traduzir_expressao_tipada(TOKEN_FECHA_PARENTESES);
                    if (arg.tipo != TOKEN_ERRO && !semantico_eh_numerico(arg))
                        semantico_erro(linha, 0, "SEM009", "esperar() exige um valor numerico");
                    gerador_escrever(" * 1000)");
                    consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos esperar");
                    EMPILHAR_VALOR(semantico_tipo_primitivo(TOKEN_VAZIO));
                    break;
                }
                if (strcmp(nome, "tamanho_texto") == 0) {
                    gerador_escrever("strlen(");
                    consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos tamanho_texto");
                    TipoInfo arg = traduzir_expressao_tipada(TOKEN_FECHA_PARENTESES);
                    if (arg.tipo != TOKEN_ERRO && arg.tipo != TOKEN_CADEIA)
                        semantico_erro(linha, 0, "SEM009", "tamanho_texto() exige uma cadeia");
                    gerador_escrever(")");
                    consumir(TOKEN_FECHA_PARENTESES, "Esperado ')'");
                    EMPILHAR_VALOR(semantico_tipo_inteiro());
                    break;
                }

                semantico_validar_identificador(nome, linha);
                TipoInfo info;
                if (token_atual.tipo == TOKEN_ABRE_PARENTESES) {
                    const char* chamada = nome;
                    if (strcmp(nome, "exibir_alerta") == 0 && !semantico_existe_funcao("exibir_alerta")) {
                        chamada = "lp_exibir_alerta";
                        gerador_escrever("lp_exibir_alerta");
                        /* traduzir_chamada_funcao ja escreve '(' */
                        TipoInfo arg[16];
                        int n = 0;
                        proximo();
                        if (token_atual.tipo != TOKEN_FECHA_PARENTESES) {
                            traduzir_argumento_funcao(&n, arg);
                            while (token_atual.tipo == TOKEN_VIRGULA) {
                                gerador_escrever(", ");
                                proximo();
                                traduzir_argumento_funcao(&n, arg);
                            }
                        }
                        gerador_escrever(")");
                        consumir(TOKEN_FECHA_PARENTESES, "Esperado ')'");
                        info = semantico_validar_chamada(chamada, n, arg, linha);
                    } else {
                        gerador_escrever(nome);
                        info = traduzir_chamada_funcao(nome, linha);
                    }
                } else {
                    info = traduzir_acesso_identificador(nome, linha);
                }
                if (unario_endereco) { info.nivel_ponteiro++; unario_endereco = 0; }
                EMPILHAR_VALOR(info);
                break;
            }

            case TOKEN_ABRE_PARENTESES: {
                gerador_escrever("(");
                proximo();
                int sub = semantico_expr_marcar();
                traduzir_expressao_ate(TOKEN_FECHA_PARENTESES);
                TipoInfo interna = semantico_expr_resultado_desde(sub);
                gerador_escrever(")");
                proximo();
                EMPILHAR_VALOR(interna);
                break;
            }

            case TOKEN_VERDADEIRO:
                gerador_escrever("1");
                proximo();
                EMPILHAR_VALOR(semantico_tipo_logico());
                break;

            case TOKEN_FALSO:
                gerador_escrever("0");
                proximo();
                EMPILHAR_VALOR(semantico_tipo_logico());
                break;

            case TOKEN_MAIS:
            case TOKEN_MENOS:
            case TOKEN_BARRA:
            case TOKEN_PERCENTUAL:
            case TOKEN_IGUAL_IGUAL:
            case TOKEN_DIFERENTE:
            case TOKEN_MENOR:
            case TOKEN_MAIOR:
            case TOKEN_MENOR_IGUAL:
            case TOKEN_MAIOR_IGUAL:
            case TOKEN_E_LOGICO:
            case TOKEN_OU_LOGICO:
            case TOKEN_ATRIBUICAO:
            case TOKEN_MAIS_IGUAL:
            case TOKEN_MENOS_IGUAL:
            case TOKEN_ASTERISCO_IGUAL:
            case TOKEN_BARRA_IGUAL:
            case TOKEN_PERCENTUAL_IGUAL: {
                TipoToken op = token_atual.tipo;
                traduzir_operador(op);
                proximo();
                int prec = precedencia(op);
                if (prec >= 0) {
                    while (no > 0 && precedencia(ops[no - 1]) >= prec) REDUZIR();
                    ops[no++] = op;
                }
                esperando_operando = 1;
                break;
            }

            default:
                goto fim;
        }
    }

fim:
    while (no > 0) REDUZIR();
    TipoInfo resultado = nv > 0 ? vals[nv - 1] : semantico_tipo_erro();
    semantico_expr_resultado_desde(marco);
    semantico_expr_empilhar(resultado);

    #undef EMPILHAR_VALOR
    #undef REDUZIR
}

void traduzir_expressao_ate(TipoToken limitador) {
    traduzir_expressao_interna(limitador, 0);
}

TipoInfo traduzir_expressao_tipada(TipoToken limitador) {
    int marcador = semantico_expr_marcar();
    traduzir_expressao_ate(limitador);
    return semantico_expr_resultado_desde(marcador);
}
