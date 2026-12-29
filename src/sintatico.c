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
extern int coluna_atual;

static int declaracao_constante_pendente = 0;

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
        int linha_retorno = token_atual.linha;
        gerador_escrever("return ");
        proximo();
        if (token_atual.tipo != TOKEN_PONTO_VIRGULA &&
            token_atual.tipo != TOKEN_FECHA_CHAVE &&
            token_atual.tipo != TOKEN_NOVA_LINHA) {
            TipoInfo valor = traduzir_expressao_tipada(TOKEN_PONTO_VIRGULA);
            semantico_validar_retorno(valor, linha_retorno);
        } else {
            semantico_validar_retorno(semantico_tipo_primitivo(TOKEN_VAZIO), linha_retorno);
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
            declaracao_constante_pendente = 1;
            comando();
            declaracao_constante_pendente = 0;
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

        case TOKEN_ABRE_PARENTESES: {
            /* Suporte a atribuicao via desreferencia entre parenteses: (*u).id = 10; */
            int linha_expr = token_atual.linha;
            proximo(); /* consome '(' */
            if (token_atual.tipo == TOKEN_ASTERISCO) {
                int niveis = 0;
                while (token_atual.tipo == TOKEN_ASTERISCO) { niveis++; proximo(); }
                char nome[256];
                strcpy(nome, token_atual.lexema);
                int linha_nome = token_atual.linha;
                proximo();
                consumir(TOKEN_FECHA_PARENTESES, "Esperado ')' apos desreferencia");
                semantico_validar_identificador(nome, linha_nome);
                gerador_escrever_formatado("(%s%s)", niveis == 1 ? "*" : "", nome);
                for (int i = 1; i < niveis && i < 7; i++) gerador_escrever("*");

                TipoInfo tipo = semantico_obter_info(nome);
                tipo.nivel_ponteiro = tipo.nivel_ponteiro > niveis ? tipo.nivel_ponteiro - niveis : 0;

                while (token_atual.tipo == TOKEN_PONTO || token_atual.tipo == TOKEN_SETA) {
                    int linha_campo = token_atual.linha;
                    int seta = (token_atual.tipo == TOKEN_SETA);
                    gerador_escrever(seta ? "->" : ".");
                    proximo();
                    char campo[256];
                    strcpy(campo, token_atual.lexema);
                    gerador_escrever(campo);
                    proximo();
                    if (tipo.tipo == TOKEN_REGISTRO && tipo.tipo_registro[0]) {
                        tipo = semantico_validar_campo_registro(tipo.tipo_registro, campo, linha_campo);
                    } else {
                        semantico_erro(linha_campo, coluna_atual, "SEM005",
                                       "acesso a campo '%s' em valor nao-registro", campo);
                        tipo = semantico_tipo_erro();
                    }
                }
                if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                    if (semantico_eh_constante(nome)) {
                        semantico_erro(linha_expr, coluna_atual, "SEM016",
                                       "nao e permitido atribuir a constante '%s'", nome);
                    }
                    gerador_escrever(" = ");
                    proximo();
                    TipoInfo rhs = traduzir_expressao_tipada(TOKEN_PONTO_VIRGULA);
                    if (!semantico_tipos_compativeis(tipo, rhs, 1)) {
                        semantico_erro(linha_expr, coluna_atual, "SEM012",
                                       "atribuicao incompativel: esperado %s, obtido %s",
                                       semantico_tipo_para_texto(tipo), semantico_tipo_para_texto(rhs));
                    }
                }
                formatador_finalizar_instrucao();
                break;
            }
            proximo();
            break;
        }

        case TOKEN_ASTERISCO: {
            int linha_expr = token_atual.linha;
            int niveis = 1;
            proximo();
            while (token_atual.tipo == TOKEN_ASTERISCO) { niveis++; proximo(); }
            char nome[256];
            int linha_nome = token_atual.linha;
            int eh_endereco = 0;
            if (token_atual.tipo == TOKEN_E_COMERCIAL) {
                eh_endereco = 1;
                proximo();
            }
            strcpy(nome, token_atual.lexema);
            linha_nome = token_atual.linha;
            proximo();
            semantico_validar_identificador(nome, linha_nome);
            char estrelas[8];
            estrelas[0] = '\0';
            for (int i = 0; i < niveis && i < 7; i++) strcat(estrelas, "*");
            TipoInfo tipo = semantico_obter_info(nome);
            if (!eh_endereco)
                tipo.nivel_ponteiro = tipo.nivel_ponteiro > niveis ? tipo.nivel_ponteiro - niveis : 0;

            int tem_ponto = (!eh_endereco && (token_atual.tipo == TOKEN_PONTO || token_atual.tipo == TOKEN_SETA));
            if (tem_ponto) {
                int seta = (token_atual.tipo == TOKEN_SETA);
                if (seta) gerador_escrever_formatado("%s%s->", estrelas, nome);
                else gerador_escrever_formatado("(*%s).", nome);
                proximo();
                char campo[256];
                strcpy(campo, token_atual.lexema);
                gerador_escrever(campo);
                proximo();
                if (tipo.tipo == TOKEN_REGISTRO && tipo.tipo_registro[0]) {
                    tipo = semantico_validar_campo_registro(tipo.tipo_registro, campo, token_atual.linha);
                }
            } else {
                gerador_escrever_formatado("%s%s%s", estrelas, eh_endereco ? "&" : "", nome);
            }
            if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                if (semantico_eh_constante(nome)) {
                    semantico_erro(linha_expr, coluna_atual, "SEM016",
                                   "nao e permitido atribuir a constante '%s'", nome);
                }
                gerador_escrever(" = ");
                proximo();
                TipoInfo rhs = traduzir_expressao_tipada(TOKEN_PONTO_VIRGULA);
                if (!semantico_tipos_compativeis(tipo, rhs, 1)) {
                    semantico_erro(linha_expr, coluna_atual, "SEM012",
                                   "atribuicao incompativel: esperado %s, obtido %s",
                                   semantico_tipo_para_texto(tipo), semantico_tipo_para_texto(rhs));
                }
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
            int linha_leitura = token_atual.linha;
            char nome_var[256];
            strcpy(nome_var, token_atual.lexema);
            semantico_validar_identificador(nome_var, linha_leitura);
            TipoInfo info_var = semantico_obter_info(nome_var);
            TipoToken tipo = info_var.tipo;
            char campo[256] = "";
            proximo();
            if (token_atual.tipo == TOKEN_PONTO) {
                proximo();
                strcpy(campo, token_atual.lexema);
                tipo = semantico_validar_campo_registro(info_var.tipo_registro, campo, token_atual.linha).tipo;
                proximo();
            } else if (info_var.dimensoes > 0) {
                tipo = info_var.tipo;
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
                gerador_escrever("ler_dados(&");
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
                    semantico_declarar(nome_var, semantico_tipo_primitivo(
                        t_var.tipo == TOKEN_INTEIRO ? TOKEN_INTEIRO :
                        t_var.tipo == TOKEN_REAL ? TOKEN_REAL :
                        t_var.tipo == TOKEN_CADEIA ? TOKEN_CADEIA : TOKEN_LOGICO),
                        token_atual.linha);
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
                gerador_escrever("else ");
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
            traduzir_declaracao_variavel_constante(declaracao_constante_pendente);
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
                traduzir_declaracao_variavel_constante(declaracao_constante_pendente);
            } else {
                char nome[256];
                int linha_nome = token_atual.linha;
                strcpy(nome, token_atual.lexema);
                semantico_validar_identificador(nome, linha_nome);
                proximo();
                if (token_atual.tipo == TOKEN_ABRE_PARENTESES) {
                    const char* alvo = nome;
                    if (strcmp(nome, "exibir_alerta") == 0 && !semantico_existe_funcao("exibir_alerta")) {
                        alvo = "lp_exibir_alerta";
                        gerador_escrever("lp_exibir_alerta");
                    } else {
                        gerador_escrever(nome);
                    }
                    traduzir_chamada_funcao(alvo, linha_nome);
                    formatador_finalizar_instrucao();
                    break;
                }
                TipoInfo lhs = traduzir_acesso_identificador(nome, linha_nome);

                if (token_atual.tipo == TOKEN_MAIS_MAIS || token_atual.tipo == TOKEN_MENOS_MENOS) {
                    if (semantico_eh_constante(nome))
                        semantico_erro(linha_nome, coluna_atual, "SEM016",
                                       "nao e permitido alterar a constante '%s'", nome);
                    else if (!semantico_eh_numerico(lhs) && lhs.tipo != TOKEN_ERRO)
                        semantico_erro(linha_nome, coluna_atual, "SEM011",
                                       "operador incremento/decremento exige valor numerico");
                    gerador_escrever(token_atual.lexema);
                    proximo();
                }
                else if (token_atual.tipo == TOKEN_ATRIBUICAO) {
                    if (semantico_eh_constante(nome))
                        semantico_erro(linha_nome, coluna_atual, "SEM016",
                                       "nao e permitido atribuir a constante '%s'", nome);
                    gerador_escrever(" = ");
                    proximo();
                    TipoInfo rhs = traduzir_expressao_tipada(TOKEN_PONTO_VIRGULA);
                    if (!semantico_tipos_compativeis(lhs, rhs, 1))
                        semantico_erro(linha_nome, coluna_atual, "SEM012",
                                       "atribuicao incompativel: '%s' (%s) recebe %s",
                                       nome, semantico_tipo_para_texto(lhs),
                                       semantico_tipo_para_texto(rhs));
                } else if (token_atual.tipo == TOKEN_MAIS_IGUAL ||
                           token_atual.tipo == TOKEN_MENOS_IGUAL ||
                           token_atual.tipo == TOKEN_ASTERISCO_IGUAL ||
                           token_atual.tipo == TOKEN_BARRA_IGUAL ||
                           token_atual.tipo == TOKEN_PERCENTUAL_IGUAL) {
                    if (semantico_eh_constante(nome))
                        semantico_erro(linha_nome, coluna_atual, "SEM016",
                                       "nao e permitido alterar a constante '%s'", nome);
                    TipoToken op = token_atual.tipo;
                    traduzir_operador(op);
                    proximo();
                    TipoInfo rhs = traduzir_expressao_tipada(TOKEN_PONTO_VIRGULA);
                    TipoInfo res = semantico_inferir_operacao(lhs, rhs, op, linha_nome);
                    if (!semantico_tipos_compativeis(lhs, res, 0))
                        semantico_erro(linha_nome, coluna_atual, "SEM012",
                                       "atribuicao composta incompativel para '%s'", nome);
                }
            }
            formatador_finalizar_instrucao();
            break;
        }
        default: proximo(); break;
    }
}

void sintatico_definir_fonte(const char* caminho) {
    if (caminho) {
        snprintf(nome_fonte_atual, sizeof(nome_fonte_atual), "%s", caminho);
        semantico_definir_fonte(caminho);
    }
}

static void processar_tokens(void) {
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
            traduzir_declaracao_variavel_constante(declaracao_constante_pendente);
            declaracao_constante_pendente = 0;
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
        } else if (token_atual.tipo == TOKEN_CONSTANTE) {
            declaracao_constante_pendente = 1;
            proximo();
        } else if (token_atual.tipo == TOKEN_IDENTIFICADOR && strcmp(token_atual.lexema, "usar") == 0) {
            proximo();
            if (token_atual.tipo == TOKEN_VALOR_CADEIA) {
                modulo_resolver(nome_fonte_atual, token_atual.lexema);
                proximo();
            }
        } else if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
            Token prox = espiar();
            if (prox.tipo == TOKEN_IDENTIFICADOR || prox.tipo == TOKEN_ASTERISCO) {
                traduzir_declaracao_variavel_constante(declaracao_constante_pendente);
                declaracao_constante_pendente = 0;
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
}

static void pre_scan_usar(void) {
    while (token_atual.tipo != TOKEN_EOF) {
        if (token_atual.tipo == TOKEN_IDENTIFICADOR && strcmp(token_atual.lexema, "usar") == 0) {
            proximo();
            if (token_atual.tipo == TOKEN_VALOR_CADEIA) {
                modulo_resolver(nome_fonte_atual, token_atual.lexema);
            }
        }
        proximo();
    }
}

int analisar(FILE* arquivo) {
    extern int coluna_atual;
    arquivo_fonte = arquivo;
    declaracao_constante_pendente = 0;
    semantico_resetar_erros();
    ast_resetar();
    modulos_resetar();
    linha_atual = 1;
    coluna_atual = 1;
    gerador_abrir("codigo_gerado.c");

    gerador_escrever("#include <stdio.h>\n#include <stdbool.h>\n#include <string.h>\n#include <stdlib.h>\n#include <unistd.h>\n\n");
    gerador_escrever("// Biblioteca padrao da Linguagem P\n");
    gerador_escrever("#include \"biblioteca_padrao.h\"\n#include \"lp_gc.h\"\n#include \"servicos.h\"\n\n");

    /* 1a. Varredura de dependencias 'usar' no fonte principal */
    proximo();
    pre_scan_usar();

    /* 1b. Traducao dos modulos antes do fonte principal */
    char ini_fonte[512];
    strcpy(ini_fonte, nome_fonte_atual);

    for (int i = 0; i < modulo_quantidade() && i < 100; i++) {
        const char* caminho = modulo_obter(i);
        if (!caminho) continue;
        if (modulo_esta_processando(caminho)) {
            fprintf(stderr, "Erro: modulo circular '%s'.\n", caminho);
            semantico_erro(0, 0, "MOD001", "modulo circular '%s'", caminho);
            continue;
        }
        FILE* fm = fopen(caminho, "r");
        if (!fm) {
            semantico_erro(0, 0, "MOD002", "nao foi possivel abrir modulo '%s'", caminho);
            continue;
        }
        FILE* fonte_salva = arquivo_fonte;
        Token atual_salvo = token_atual;
        Token lookahead_salvo = token_lookahead;
        int tem_lookahead_salvo = tem_lookahead;
        int linha_salva = linha_atual;
        int coluna_salva = coluna_atual;
        char nome_fonte_salvo[512];
        strcpy(nome_fonte_salvo, nome_fonte_atual);

        arquivo_fonte = fm;
        modulo_marcar_processando(caminho);
        sintatico_definir_fonte(caminho);
        linha_atual = 1;
        coluna_atual = 1;
        tem_lookahead = 0;
        gerador_escrever_formatado("\n// --- Modulo: %s ---\n", caminho);
        proximo();
        processar_tokens();
        modulo_desmarcar_processando(caminho);
        fclose(fm);

        arquivo_fonte = fonte_salva;
        token_atual = atual_salvo;
        token_lookahead = lookahead_salvo;
        tem_lookahead = tem_lookahead_salvo;
        linha_atual = linha_salva;
        coluna_atual = coluna_salva;
        strcpy(nome_fonte_atual, nome_fonte_salvo);
        semantico_definir_fonte(nome_fonte_salvo);
    }

    /* 2. Traducao do fonte principal */
    rewind(arquivo);
    arquivo_fonte = arquivo;
    linha_atual = 1;
    coluna_atual = 1;
    tem_lookahead = 0;
    strcpy(nome_fonte_atual, ini_fonte);
    semantico_definir_fonte(ini_fonte);
    proximo();
    processar_tokens();

    gerador_fechar();
    return semantico_quantidade_erros() + modulo_quantidade_erros();
}