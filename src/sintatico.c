#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sintatico.h"
#include "lexico.h"
#include "semantico.h"
#include "tradutores.h"
#include "gerador.h"
#include "biblioteca_padrao.h"
#include "ast.h"
#include "modulos.h"

// Globais
Token token_atual;
Token token_lookahead;
int tem_lookahead = 0;
FILE* arquivo_fonte;
int escopo_global = 0;
char nome_fonte_atual[512] = "arquivo.lp";

extern int linha_atual;

// Protótipo antecipado
void comando();

void proximo() {
    if (tem_lookahead) {
        token_atual = token_lookahead;
        tem_lookahead = 0;
    } else {
        token_atual = proximo_token(arquivo_fonte);
    }
}

Token espiar() {
    if (!tem_lookahead) {
        token_lookahead = proximo_token(arquivo_fonte);
        tem_lookahead = 1;
    }
    return token_lookahead;
}

void consumir(TipoToken tipo, const char* msg) {
    if (token_atual.tipo == tipo) proximo();
    else {
        fprintf(stderr, "Erro Sintatico na linha %d, coluna %d: %s (Encontrado: %s, Lexema: %s)\n", 
                token_atual.linha, token_atual.coluna, msg, tipo_token_para_string(token_atual.tipo), token_atual.lexema);
        exit(1);
    }
}

void bloco() {
    consumir(TOKEN_ABRE_CHAVE, "Esperado '{'");
    semantico_entrar_escopo();
    traduzir_abrir_bloco();
    while (token_atual.tipo != TOKEN_FECHA_CHAVE && token_atual.tipo != TOKEN_EOF) {
        comando();
    }
    consumir(TOKEN_FECHA_CHAVE, "Esperado '}'");
    traduzir_fechar_bloco();
    semantico_sair_escopo();
}

void comando() {
    if (token_atual.tipo == TOKEN_PONTO_VIRGULA) {
        proximo();
        return;
    }
    if (token_atual.tipo == TOKEN_NOVA_LINHA) {
        proximo();
        return;
    }

    // Suporte para o loop 'sempre' (Teste 19.lp)
    if (strcmp(token_atual.lexema, "sempre") == 0) {
        gerador_escrever("while (1) ");
        proximo();
        bloco();
        return;
    }

    // Tratamento unificado de RETORNO e RETORNE (Testes 40 e 68)
    if (token_atual.tipo == TOKEN_RETORNO || strcmp(token_atual.lexema, "retorne") == 0) {
        gerador_escrever("return ");
        proximo();
        if (token_atual.tipo != TOKEN_PONTO_VIRGULA && token_atual.tipo != TOKEN_FECHA_CHAVE) {
            traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
        }
        formatador_finalizar_instrucao();
        return;
    }

    switch (token_atual.tipo) {
        case TOKEN_ABRE_CHAVE:
            bloco();
            break;

        case TOKEN_CONSTANTE:
            proximo();
            comando();
            break;

        case TOKEN_ESCOLHA:
            proximo();
            consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos escolha");
            gerador_escrever("switch (");
            traduzir_expressao_ate(TOKEN_FECHA_PARENTESES);
            gerador_escrever(") {\n");
            consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos escolha");
            consumir(TOKEN_ABRE_CHAVE, "Esperado '{' apos escolha");
            while (token_atual.tipo != TOKEN_FECHA_CHAVE && token_atual.tipo != TOKEN_EOF) {
                if (token_atual.tipo == TOKEN_NOVA_LINHA) {
                    proximo();
                    continue;
                }
                if (token_atual.tipo == TOKEN_CASO) {
                    proximo();
                    gerador_escrever("case ");
                    traduzir_expressao_ate(TOKEN_DOIS_PONTOS);
                    gerador_escrever(":\n");
                    consumir(TOKEN_DOIS_PONTOS, "Esperado ':' apos caso");
                } else if (token_atual.tipo == TOKEN_PADRAO) {
                    proximo();
                    consumir(TOKEN_DOIS_PONTOS, "Esperado ':' apos padrao");
                    gerador_escrever("default:\n");
                } else {
                    comando();
                    if (token_atual.tipo == TOKEN_CASO || token_atual.tipo == TOKEN_PADRAO) {
                        gerador_escrever("break;\n");
                    }
                }
            }
            consumir(TOKEN_FECHA_CHAVE, "Esperado '}' apos escolha");
            gerador_escrever("}\n");
            break;

        case TOKEN_ASTERISCO: {
            int niveis = 1;
            proximo();
            while (token_atual.tipo == TOKEN_ASTERISCO) {
                niveis++;
                proximo();
            }
            if (token_atual.tipo == TOKEN_ABRE_PARENTESES) {
                proximo();
                char nome[256];
                strcpy(nome, token_atual.lexema);
                proximo();
                consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos desreferencia");
                gerador_escrever_formatado("(*%s)", nome);
                if (token_atual.tipo == TOKEN_PONTO) {
                    gerador_escrever(".");
                    proximo();
                    gerador_escrever(token_atual.lexema);
                    proximo();
                }
            } else if (token_atual.tipo == TOKEN_E_COMERCIAL) {
                proximo();
                char nome[256];
                strcpy(nome, token_atual.lexema);
                gerador_escrever_formatado("*&%s", nome);
                proximo();
            } else {
                char nome[256];
                strcpy(nome, token_atual.lexema);
                proximo();
                char estrelas[8];
                estrelas[0] = '\0';
                for (int i = 0; i < niveis && i < 7; i++) strcat(estrelas, "*");
                if (token_atual.tipo == TOKEN_PONTO) {
                    gerador_escrever_formatado("(*%s).", nome);
                    proximo();
                    gerador_escrever(token_atual.lexema);
                    proximo();
                } else if (token_atual.tipo == TOKEN_SETA) {
                    gerador_escrever_formatado("%s%s", estrelas, nome);
                    gerador_escrever("->");
                    proximo();
                    gerador_escrever(token_atual.lexema);
                    proximo();
                } else {
                    gerador_escrever_formatado("%s%s", estrelas, nome);
                }
            }
            if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                gerador_escrever(" = ");
                proximo();
                traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
            }
            formatador_finalizar_instrucao();
            break;
        }
        case TOKEN_EXIBIR:
            traduzir_comando_exibir();
            formatador_finalizar_instrucao();
            break;

        case TOKEN_LER: {
            proximo();
            consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos ler");
            char nome_var[256];
            strcpy(nome_var, token_atual.lexema);
            TipoToken tipo = semantico_obter_tipo(nome_var);
            char campo[256] = "";
            proximo();
            if (token_atual.tipo == TOKEN_PONTO) {
                proximo();
                strcpy(campo, token_atual.lexema);
                tipo = semantico_obter_tipo_campo(nome_var, campo);
                proximo();
            } else if (semantico_obter_dimensoes(nome_var) > 0) {
                tipo = semantico_obter_tipo(nome_var);
            }
            if (tipo == TOKEN_INTEIRO) {
                gerador_escrever("scanf(\"%d\", &");
                gerador_escrever(nome_var);
                if (campo[0]) {
                    gerador_escrever_formatado(".%s", campo);
                    if (token_atual.tipo == TOKEN_ABRE_COLCHETE) traduzir_acesso_identificador("", 0);
                } else traduzir_acesso_identificador("", 0);
                gerador_escrever(")");
            } else if (tipo == TOKEN_REAL) {
                gerador_escrever(nome_var);
                if (campo[0]) {
                    gerador_escrever_formatado(".%s", campo);
                    if (token_atual.tipo == TOKEN_ABRE_COLCHETE) traduzir_acesso_identificador("", 0);
                } else traduzir_acesso_identificador("", 0);
                gerador_escrever(" = ler_numero()");
            } else {
                gerador_escrever("ler_dados(");
                gerador_escrever(nome_var);
                if (campo[0]) {
                    gerador_escrever_formatado(".%s", campo);
                    if (token_atual.tipo == TOKEN_ABRE_COLCHETE) traduzir_acesso_identificador("", 0);
                } else traduzir_acesso_identificador("", 0);
                gerador_escrever(")");
            }
            consumir(TOKEN_FECHA_PARENTESES, "Esperado ')'");
            formatador_finalizar_instrucao();
            break;
        }

        case TOKEN_PARA: {
            proximo();
            consumir(TOKEN_ABRE_PARENTESES, "Esperado '(' apos para");
            Token t_var = token_atual;
            proximo();
            if (token_atual.tipo == TOKEN_DE) {
                proximo();
                char inicio[50], fim[50];
                strcpy(inicio, token_atual.lexema); proximo();
                consumir(TOKEN_ATE, "Esperado 'ate'");
                strcpy(fim, token_atual.lexema); proximo();
                consumir(TOKEN_FECHA_PARENTESES, "Esperado ')'");
                gerador_escrever_formatado("for (%s = %s; %s <= %s; %s++) ", 
                    t_var.lexema, inicio, t_var.lexema, fim, t_var.lexema);
            } else {
                gerador_escrever("for (");
                if (t_var.tipo == TOKEN_INTEIRO || t_var.tipo == TOKEN_REAL ||
                    t_var.tipo == TOKEN_CADEIA || t_var.tipo == TOKEN_LOGICO) {
                    const char* tipo_c = t_var.tipo == TOKEN_INTEIRO ? "int" :
                                        t_var.tipo == TOKEN_REAL ? "double" :
                                        t_var.tipo == TOKEN_CADEIA ? "char*" : "bool";
                    char nome_var[256];
                    strcpy(nome_var, token_atual.lexema);
                    semantico_adicionar(nome_var,
                        t_var.tipo == TOKEN_INTEIRO ? TOKEN_INTEIRO :
                        t_var.tipo == TOKEN_REAL ? TOKEN_REAL :
                        t_var.tipo == TOKEN_CADEIA ? TOKEN_CADEIA : TOKEN_LOGICO,
                        1);
                    gerador_escrever_formatado("%s %s", tipo_c, nome_var);
                    proximo();
                    if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                        gerador_escrever(" = ");
                        proximo();
                        traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
                    }
                } else {
                    gerador_escrever(t_var.lexema);
                    traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
                }
                gerador_escrever("; ");
                proximo();
                traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
                gerador_escrever("; "); proximo();
                traduzir_expressao_ate(TOKEN_FECHA_PARENTESES);
                gerador_escrever(") "); proximo();
            }
            bloco();
            break;
        }

        case TOKEN_SE:
            traduzir_inicio_se();
            bloco();
            if (token_atual.tipo == TOKEN_SENAO) {
                proximo();
                if (token_atual.tipo == TOKEN_SE) comando();
                else bloco();
            }
            break;

        case TOKEN_ENQUANTO:
            traduzir_inicio_enquanto();
            bloco();
            break;

        case TOKEN_INTEIRO:
        case TOKEN_REAL:
        case TOKEN_CADEIA:
        case TOKEN_LOGICO:
        case TOKEN_VAZIO:
            traduzir_declaracao_variavel();
            if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                gerador_escrever(" = ");
                proximo();
                traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
            }
            formatador_finalizar_instrucao();
            break;

        case TOKEN_IDENTIFICADOR: {
            if (strcmp(token_atual.lexema, "usar") == 0) {
                proximo();
                if (token_atual.tipo == TOKEN_VALOR_CADEIA) {
                    modulo_resolver(nome_fonte_atual, token_atual.lexema);
                    proximo();
                }
                return;
            }
            Token prox = espiar();
            if (prox.tipo == TOKEN_IDENTIFICADOR || prox.tipo == TOKEN_ASTERISCO) {
                traduzir_declaracao_variavel();
                if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                    gerador_escrever(" = ");
                    proximo();
                    traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
                }
            } else {
                char nome[256];
                strcpy(nome, token_atual.lexema);
                proximo();
                traduzir_acesso_identificador(nome, 0);

                if (token_atual.tipo == TOKEN_MAIS_MAIS || token_atual.tipo == TOKEN_MENOS_MENOS) {
                    gerador_escrever(token_atual.lexema);
                    proximo();
                } 
                else if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                    gerador_escrever(" = ");
                    proximo();
                    traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
                } else if (token_atual.tipo == TOKEN_MAIS_IGUAL ||
                           token_atual.tipo == TOKEN_MENOS_IGUAL ||
                           token_atual.tipo == TOKEN_ASTERISCO_IGUAL ||
                           token_atual.tipo == TOKEN_BARRA_IGUAL ||
                           token_atual.tipo == TOKEN_PERCENTUAL_IGUAL) {
                    traduzir_operador(token_atual.tipo);
                    proximo();
                    traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
                }
            }
            formatador_finalizar_instrucao();
            break;
        }
        default: proximo(); break;
    }
}

void sintatico_definir_fonte(const char* caminho) {
    if (caminho) snprintf(nome_fonte_atual, sizeof(nome_fonte_atual), "%s", caminho);
}

int analisar(FILE* arquivo) {
    arquivo_fonte = arquivo;
    semantico_resetar_erros();
    ast_resetar();
    modulos_resetar();
    linha_atual = 1; 
    gerador_abrir("codigo_gerado.c");
    
    gerador_escrever("#include <stdio.h>\n#include <stdbool.h>\n#include <string.h>\n#include <stdlib.h>\n#include <unistd.h>\n\n");
    gerador_escrever("// Biblioteca padrao da Linguagem P\n");
    gerador_escrever("#include \"biblioteca_padrao.h\"\n\n");
    
    proximo();
    while (token_atual.tipo != TOKEN_EOF) {
        if (token_atual.tipo == TOKEN_REGISTRO) {
            traduzir_definicao_registro();
        } else if (token_atual.tipo == TOKEN_FUNCAO) {
            traduzir_declaracao_funcao();
        } else if (token_atual.tipo == TOKEN_INTEIRO ||
                   token_atual.tipo == TOKEN_REAL ||
                   token_atual.tipo == TOKEN_CADEIA ||
                   token_atual.tipo == TOKEN_LOGICO ||
                   token_atual.tipo == TOKEN_VAZIO) {
            traduzir_declaracao_variavel();
            if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                gerador_escrever(" = ");
                proximo();
                traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
            }
            formatador_finalizar_instrucao();
            if (token_atual.tipo == TOKEN_PONTO_VIRGULA) proximo();
            if (token_atual.tipo == TOKEN_NOVA_LINHA) proximo();
        } else if (token_atual.tipo == TOKEN_INICIO) {
            proximo();
            if (token_atual.tipo == TOKEN_ABRE_PARENTESES) {
                consumir(TOKEN_ABRE_PARENTESES, "Esperado '('");
                consumir(TOKEN_FECHA_PARENTESES, "Esperado ')'");
            }
            gerador_escrever("int main() ");
            bloco();
        } else if (token_atual.tipo == TOKEN_IDENTIFICADOR && strcmp(token_atual.lexema, "usar") == 0) {
            proximo();
            if (token_atual.tipo == TOKEN_VALOR_CADEIA) {
                modulo_resolver(nome_fonte_atual, token_atual.lexema);
                proximo();
            }
        } else if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
            Token prox = espiar();
            if (prox.tipo == TOKEN_IDENTIFICADOR || prox.tipo == TOKEN_ASTERISCO) {
                traduzir_declaracao_variavel();
                if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                    gerador_escrever(" = ");
                    proximo();
                    traduzir_expressao_ate(TOKEN_PONTO_VIRGULA);
                }
                formatador_finalizar_instrucao();
                if (token_atual.tipo == TOKEN_PONTO_VIRGULA) proximo();
                if (token_atual.tipo == TOKEN_NOVA_LINHA) proximo();
            } else {
                proximo();
            }
        } else {
            proximo();
        }
    }
    gerador_fechar();
    return semantico_quantidade_erros() + modulo_quantidade_erros();
}