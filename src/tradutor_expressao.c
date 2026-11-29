#include <stdio.h>
#include <string.h>
#include "tradutores.h"
#include "lexico.h"
#include "gerador.h"
#include "semantico.h"
#include <ctype.h>

extern Token token_atual;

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

void traduzir_expressao_ate(TipoToken limitador) {
    int ultimo_operando = 0;
    while (token_atual.tipo != limitador && 
           token_atual.tipo != TOKEN_EOF && 
           token_atual.tipo != TOKEN_ATE &&
           token_atual.tipo != TOKEN_PONTO_VIRGULA &&
           token_atual.tipo != TOKEN_NOVA_LINHA) {
        
        if (token_atual.tipo == TOKEN_ASTERISCO) {
            if (ultimo_operando) {
                gerador_escrever(" * ");
                proximo();
                ultimo_operando = 0;
                continue;
            }
            int niveis = 1;
            proximo();
            while (token_atual.tipo == TOKEN_ASTERISCO) {
                niveis++;
                proximo();
            }
            if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
                char nome[256];
                strcpy(nome, token_atual.lexema);
                proximo();
                if (token_atual.tipo == TOKEN_PONTO) {
                    gerador_escrever_formatado("(*%s).", nome);
                    proximo();
                    gerador_escrever(token_atual.lexema);
                    proximo();
                } else {
                    char estrelas[8];
                    estrelas[0] = '\0';
                    for (int i = 0; i < niveis && i < 7; i++) strcat(estrelas, "*");
                    gerador_escrever_formatado("%s%s", estrelas, nome);
                }
            } else {
                gerador_escrever("*");
            }
            continue;
        }
        if (token_atual.tipo == TOKEN_E_COMERCIAL) {
            gerador_escrever("&");
            proximo();
            continue;
        }
        if (token_atual.tipo == TOKEN_NAO_LOGICO) {
            gerador_escrever("!");
            proximo();
            continue;
        }
        if (token_atual.tipo == TOKEN_MENOS) {
            gerador_escrever(" - ");
            proximo();
            continue; 
        }

        switch (token_atual.tipo) {
            case TOKEN_VALOR_INTEIRO:
            case TOKEN_VALOR_REAL:
                gerador_escrever(token_atual.lexema);
                proximo();
                ultimo_operando = 1;
                break;

            case TOKEN_VALOR_CADEIA:
                // Aqui garantimos que a string vá com aspas para o C
                gerador_escrever("\"");
                gerador_escrever(token_atual.lexema);
                gerador_escrever("\"");
                proximo();
                ultimo_operando = 1;
                break;

            case TOKEN_LER: {
                proximo(); 
                consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos ler");
                if (token_atual.tipo == TOKEN_FECHA_PARENTESES) {
                    gerador_escrever("ler_numero()");
                } else {
                    char nome_var[256];
                    strcpy(nome_var, token_atual.lexema);
                    TipoToken tipo = semantico_obter_tipo(nome_var);
                    if (tipo == TOKEN_INTEIRO) {
                        gerador_escrever_formatado("scanf(\"%%d\", &%s)", nome_var);
                    } else if (isdigit((unsigned char)nome_var[0])) {
                        gerador_escrever("ler_numero()");
                    } else {
                        gerador_escrever_formatado("ler_dados(&%s)", nome_var);
                    }
                    proximo();
                }
                consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos ler");
                break;
            }

            case TOKEN_IDENTIFICADOR: {
                char nome[256];
                int linha = token_atual.linha;
                strcpy(nome, token_atual.lexema);
                proximo();
                semantico_validar_identificador(nome, linha);
                if (strcmp(nome, "E") == 0) {
                    gerador_escrever(" && ");
                } else if (strcmp(nome, "e") == 0 && token_atual.tipo != TOKEN_PONTO &&
                           token_atual.tipo != TOKEN_ABRE_COLCHETE) {
                    gerador_escrever(" && ");
                } else
                
                if (strcmp(nome, "esperar") == 0) {
                    gerador_escrever("usleep");
                    gerador_escrever("(");
                    traduzir_expressao_ate(TOKEN_FECHA_PARENTESES);
                    gerador_escrever(" * 1000)");
                    proximo();
                } else if (strcmp(nome, "tamanho_texto") == 0) {
                    gerador_escrever("strlen(");
                    consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos tamanho_texto");
                    traduzir_expressao_ate(TOKEN_FECHA_PARENTESES);
                    gerador_escrever(")");
                    consumir(TOKEN_FECHA_PARENTESES, "Esperado ')'");
                } else {
                    traduzir_acesso_identificador(nome, 0);
                }
                ultimo_operando = 1;
                break;
            }

            case TOKEN_ABRE_PARENTESES:
                gerador_escrever("(");
                proximo();
                traduzir_expressao_ate(TOKEN_FECHA_PARENTESES);
                gerador_escrever(")");
                proximo();
                ultimo_operando = 1;
                break;

            case TOKEN_VERDADEIRO:
                gerador_escrever("1");
                proximo();
                ultimo_operando = 1;
                break;

            case TOKEN_FALSO:
                gerador_escrever("0");
                proximo();
                ultimo_operando = 1;
                break;

            case TOKEN_MAIS:
            case TOKEN_MENOS:
            case TOKEN_ASTERISCO:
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
            case TOKEN_SETA:
            case TOKEN_PONTO:
            case TOKEN_MAIS_MAIS:
            case TOKEN_MENOS_MENOS:
            case TOKEN_MAIS_IGUAL:
            case TOKEN_MENOS_IGUAL:
            case TOKEN_ASTERISCO_IGUAL:
            case TOKEN_BARRA_IGUAL:
            case TOKEN_PERCENTUAL_IGUAL:
                traduzir_operador(token_atual.tipo);
                proximo();
                ultimo_operando = 0;
                break;

            case TOKEN_VIRGULA:
                gerador_escrever(", ");
                proximo();
                break;

            default:
                return; 
        }
    }
}