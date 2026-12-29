#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tradutores.h"
#include "lexico.h"
#include "gerador.h"
#include "semantico.h"

extern Token token_atual;
extern int linha_atual;
extern int coluna_atual;

static TipoInfo tipo_base_de_token(TipoToken tk) {
    switch (tk) {
        case TOKEN_INTEIRO: return semantico_tipo_inteiro();
        case TOKEN_REAL: return semantico_tipo_real();
        case TOKEN_CADEIA: return semantico_tipo_cadeia();
        case TOKEN_LOGICO: return semantico_tipo_logico();
        case TOKEN_VAZIO: return semantico_tipo_primitivo(TOKEN_VAZIO);
        default: return semantico_tipo_erro();
    }
}

void traduzir_refinamento_opcional(TipoInfo* info) {
    if (!info || token_atual.tipo != TOKEN_ABRE_CHAVE) return;
    int linha = token_atual.linha;
    proximo();
    double minimo = 0.0, maximo = 0.0;
    if (token_atual.tipo == TOKEN_VALOR_INTEIRO || token_atual.tipo == TOKEN_VALOR_REAL) {
        minimo = atof(token_atual.lexema);
        proximo();
    } else {
        semantico_erro(linha, coluna_atual, "REF001", "limite minimo do refinamento deve ser numerico");
    }
    if (token_atual.tipo == TOKEN_PONTO_PONTO) {
        proximo();
        if (token_atual.tipo == TOKEN_VALOR_INTEIRO || token_atual.tipo == TOKEN_VALOR_REAL) {
            maximo = atof(token_atual.lexema);
            proximo();
        } else {
            semantico_erro(linha, coluna_atual, "REF001", "limite maximo do refinamento deve ser numerico");
        }
    } else {
        semantico_erro(linha, coluna_atual, "REF001", "intervalo de refinamento deve usar '..'");
    }
    consumir(TOKEN_FECHA_CHAVE, "Esperado '}' no refinamento do tipo");
    if (minimo > maximo) {
        semantico_erro(linha, coluna_atual, "REF001", "intervalo de refinamento vazio (%g..%g)", minimo, maximo);
    }
    if (info->tipo == TOKEN_INTEIRO || info->tipo == TOKEN_REAL) {
        *info = semantico_refinar(*info, minimo, maximo);
    } else {
        semantico_erro(linha, coluna_atual, "REF001",
                       "refinamento de intervalo exige tipo numerico (inteiro ou real)");
    }
}

void traduzir_guarda_refinamento(TipoInfo info, const char* nome, int linha) {
    if (!info.tem_refinamento) return;
    gerador_escrever_formatado(
        "lp_verificar_refinamento((double)(%s), %g, %g, \"%s\", %d);\n",
        nome ? nome : "", info.ref_min, info.ref_max, nome ? nome : "<expressao>", linha);
    formatador_indentar();
}

TipoInfo traduzir_declaracao_variavel_opcao(int eh_constante, int registrar_simbolo) {
    int linha = token_atual.linha;
    char tipo_c[64];
    TipoInfo info = semantico_tipo_erro();

    if (token_atual.tipo == TOKEN_INTEIRO || token_atual.tipo == TOKEN_REAL ||
        token_atual.tipo == TOKEN_CADEIA || token_atual.tipo == TOKEN_LOGICO ||
        token_atual.tipo == TOKEN_VAZIO) {
        info = tipo_base_de_token(token_atual.tipo);
        strcpy(tipo_c, info.tipo == TOKEN_INTEIRO ? "int" :
                      info.tipo == TOKEN_REAL ? "double" :
                      info.tipo == TOKEN_CADEIA ? "char*" :
                      info.tipo == TOKEN_LOGICO ? "bool" : "void");
        proximo();
    } else if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
        strncpy(tipo_c, token_atual.lexema, sizeof(tipo_c) - 1);
        tipo_c[sizeof(tipo_c) - 1] = '\0';
        if (!semantico_existe_registro(tipo_c)) {
            semantico_erro(linha, coluna_atual, "SEM013",
                           "tipo '%s' nao foi declarado", tipo_c);
        }
        info.tipo = TOKEN_REGISTRO;
        strncpy(info.tipo_registro, tipo_c, sizeof(info.tipo_registro) - 1);
        proximo();
    } else {
        strcpy(tipo_c, "int");
        info = semantico_tipo_inteiro();
        semantico_erro(linha, coluna_atual, "SEM013", "tipo ausente na declaracao");
    }

    traduzir_refinamento_opcional(&info);

    while (token_atual.tipo == TOKEN_ASTERISCO) {
        strcat(tipo_c, "*");
        info.nivel_ponteiro++;
        proximo();
    }

    char nome_original[256];
    strcpy(nome_original, token_atual.lexema);
    consumir(TOKEN_IDENTIFICADOR, "Esperado nome da variavel");

    gerador_escrever_formatado("%s %s", tipo_c, nome_original);

    while (token_atual.tipo == TOKEN_ABRE_COLCHETE) {
        gerador_escrever("[");
        proximo();
        if (token_atual.tipo == TOKEN_VALOR_INTEIRO) {
            gerador_escrever(token_atual.lexema);
        } else if (token_atual.tipo == TOKEN_IDENTIFICADOR) {
            semantico_validar_identificador(token_atual.lexema, token_atual.linha);
            gerador_escrever(token_atual.lexema);
        } else {
            semantico_erro(token_atual.linha, coluna_atual, "SEM014",
                           "tamanho de vetor invalido na declaracao de '%s'", nome_original);
        }
        proximo();
        consumir(TOKEN_FECHA_COLCHETE, "Esperado ']'");
        gerador_escrever("]");
        info.dimensoes++;
    }
    info.eh_constante = eh_constante;
    if (registrar_simbolo) semantico_declarar(nome_original, info, linha);

    if (token_atual.tipo == TOKEN_ATRIBUICAO) {
        gerador_escrever(" = ");
        proximo();
        TipoInfo inicializador = traduzir_expressao_tipada(TOKEN_PONTO_VIRGULA);
        if (!semantico_tipos_compativeis(info, inicializador, 1)) {
            semantico_erro(linha, coluna_atual, "SEM012",
                           "inicializacao incompativel de '%s' (%s) com %s",
                           nome_original, semantico_tipo_para_texto(info),
                           semantico_tipo_para_texto(inicializador));
        }
        semantico_validar_refinamento(info, inicializador, nome_original, "REF001", linha);
        traduzir_guarda_refinamento(info, nome_original, linha);
    }
    return info;
}

void traduzir_declaracao_variavel_constante(int eh_constante) {
    traduzir_declaracao_variavel_opcao(eh_constante, 1);
}

void traduzir_declaracao_variavel(void) {
    traduzir_declaracao_variavel_opcao(0, 1);
}

TipoInfo traduzir_tipo_acesso(const char* nome, TipoInfo base) {
    (void)nome;
    return base;
}

TipoInfo traduzir_acesso_identificador(const char* nome, int linha) {
    TipoInfo tipo = semantico_tipo_erro();

    if (nome && nome[0] != '\0') {
        semantico_validar_identificador(nome, linha > 0 ? linha : token_atual.linha);
        tipo = semantico_obter_info(nome);
        if (strcmp(nome, "exibir_alerta") == 0 && !semantico_existe_funcao("exibir_alerta")) {
            gerador_escrever("lp_exibir_alerta");
        } else {
            gerador_escrever(nome);
        }
    }

    while (token_atual.tipo == TOKEN_ABRE_COLCHETE ||
           token_atual.tipo == TOKEN_PONTO ||
           token_atual.tipo == TOKEN_SETA ||
           token_atual.tipo == TOKEN_ABRE_PARENTESES) {

        int linha_acesso = token_atual.linha;

        if (token_atual.tipo == TOKEN_ABRE_COLCHETE) {
            gerador_escrever("[");
            proximo();
            TipoInfo indice = traduzir_expressao_tipada(TOKEN_FECHA_COLCHETE);
            if (indice.tipo != TOKEN_ERRO && !semantico_eh_numerico(indice)) {
                semantico_erro(linha_acesso, coluna_atual, "SEM015",
                               "indice de vetor deve ser numerico, obtido %s",
                               semantico_tipo_para_texto(indice));
            }
            gerador_escrever("]");
            proximo();
            if (tipo.dimensoes > 0) tipo.dimensoes--;
            else if (tipo.nivel_ponteiro > 0) tipo.nivel_ponteiro--;
            continue;
        }

        if (token_atual.tipo == TOKEN_PONTO) {
            gerador_escrever(".");
            proximo();
            char campo[256];
            strcpy(campo, token_atual.lexema);
            gerador_escrever(campo);
            proximo();
            if (tipo.tipo == TOKEN_REGISTRO && tipo.tipo_registro[0]) {
                tipo = semantico_validar_campo_registro(tipo.tipo_registro, campo, linha_acesso);
            } else if (tipo.tipo != TOKEN_ERRO) {
                semantico_erro(linha_acesso, coluna_atual, "SEM005",
                               "acesso '.%s' em valor nao-registro (%s)",
                               campo, semantico_tipo_para_texto(tipo));
                tipo = semantico_tipo_erro();
            }
            continue;
        }

        if (token_atual.tipo == TOKEN_SETA) {
            gerador_escrever("->");
            proximo();
            char campo[256];
            strcpy(campo, token_atual.lexema);
            gerador_escrever(campo);
            proximo();
            if (tipo.nivel_ponteiro > 0 && tipo.tipo == TOKEN_REGISTRO && tipo.tipo_registro[0]) {
                tipo = semantico_validar_campo_registro(tipo.tipo_registro, campo, linha_acesso);
            } else if (tipo.tipo != TOKEN_ERRO) {
                semantico_erro(linha_acesso, coluna_atual, "SEM005",
                               "acesso '->%s' exige ponteiro para registro, obtido %s",
                               campo, semantico_tipo_para_texto(tipo));
                tipo = semantico_tipo_erro();
            }
            continue;
        }

        if (token_atual.tipo == TOKEN_ABRE_PARENTESES) {
            /* Chamada de funcao: tratada por traduzir_chamada_funcao no chamador */
            break;
        }
    }

    return tipo;
}
