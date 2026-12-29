#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "lexico.h"

int linha_atual = 1;
int coluna_atual = 1;
static int coluna_inicio_token = 1;
static int coluna_antes_nova_linha = 1;

static int ler_c(FILE* arquivo) {
    int c = fgetc(arquivo);
    if (c == '\n') {
        coluna_antes_nova_linha = coluna_atual;
        linha_atual++;
        coluna_atual = 1;
    } else if (c != EOF) {
        coluna_atual++;
    }
    return c;
}

static void devolver_c(int c, FILE* arquivo) {
    if (c == EOF) return;
    ungetc(c, arquivo);
    if (c == '\n') {
        linha_atual--;
        coluna_atual = coluna_antes_nova_linha;
    } else if (coluna_atual > 1) {
        coluna_atual--;
    }
}

Token criar_token(TipoToken tipo, const char* lexema) {
    Token t;
    t.tipo = tipo;
    t.linha = linha_atual;
    t.coluna = coluna_inicio_token;
    strncpy(t.lexema, lexema, 255);
    t.lexema[255] = '\0';
    return t;
}

Token proximo_token(FILE* arquivo) {
    int c;

    while ((c = ler_c(arquivo)) != EOF) {
        coluna_inicio_token = coluna_atual;

        if (c == '\r') {
            int prox = ler_c(arquivo);
            if (prox != '\n') devolver_c(prox, arquivo);
            linha_atual++;
            coluna_atual = 1;
            return criar_token(TOKEN_NOVA_LINHA, "\\n");
        }
        if (c == '\n') {
            coluna_inicio_token = coluna_antes_nova_linha;
            return criar_token(TOKEN_NOVA_LINHA, "\\n");
        }
        if (isspace(c)) continue;

        // Comentários de linha '#'
        if (c == '#') {
            while ((c = ler_c(arquivo)) != EOF && c != '\n');
            continue;
        }

        // Comentários de bloco /* ... */
        if (c == '/') {
            int prox = ler_c(arquivo);
            if (prox == '*') {
                while ((c = ler_c(arquivo)) != EOF) {
                    if (c == '*') {
                        int fim = ler_c(arquivo);
                        if (fim == '/') break;
                        devolver_c(fim, arquivo);
                    }
                }
                continue;
            }
            devolver_c(prox, arquivo);
        }

        // Comentários de linha dupla //
        if (c == '/') {
            int prox = ler_c(arquivo);
            if (prox == '/') {
                while ((c = ler_c(arquivo)) != EOF && c != '\n');
                continue;
            }
            devolver_c(prox, arquivo);
        }

        // Identificadores e Palavras-chave
        if (isalpha(c) || c == '_') {
            char lexema[256];
            int i = 0;
            lexema[i++] = (char)c;
            while (isalnum(c = ler_c(arquivo)) || c == '_') {
                if (i < 255) lexema[i++] = (char)c;
            }
            devolver_c(c, arquivo);
            lexema[i] = '\0';

            // Mapeamento de Palavras-chave
            if (strcmp(lexema, "inicio") == 0) return criar_token(TOKEN_INICIO, lexema);
            if (strcmp(lexema, "inteiro") == 0) return criar_token(TOKEN_INTEIRO, lexema);
            if (strcmp(lexema, "real") == 0) return criar_token(TOKEN_REAL, lexema);
            if (strcmp(lexema, "cadeia") == 0) return criar_token(TOKEN_CADEIA, lexema);
            if (strcmp(lexema, "logico") == 0) return criar_token(TOKEN_LOGICO, lexema);

            // Suporte a 'vazio' e 'void' (Teste 59)
            if (strcmp(lexema, "vazio") == 0 || strcmp(lexema, "void") == 0)
                return criar_token(TOKEN_VAZIO, lexema);

            if (strcmp(lexema, "se") == 0) return criar_token(TOKEN_SE, lexema);
            if (strcmp(lexema, "senao") == 0) return criar_token(TOKEN_SENAO, lexema);
            if (strcmp(lexema, "enquanto") == 0) return criar_token(TOKEN_ENQUANTO, lexema);

            // Suporte a 'sempre' (Teste 19) - Mapeado como ENQUANTO para facilitar tradução
            if (strcmp(lexema, "sempre") == 0) return criar_token(TOKEN_ENQUANTO, lexema);

            if (strcmp(lexema, "para") == 0) return criar_token(TOKEN_PARA, lexema);
            if (strcmp(lexema, "de") == 0) return criar_token(TOKEN_DE, lexema);
            if (strcmp(lexema, "ate") == 0) return criar_token(TOKEN_ATE, lexema);

            // Aceita 'retorne' e 'retorno' (Teste 40)
            if (strcmp(lexema, "retorne") == 0 || strcmp(lexema, "retorno") == 0)
                return criar_token(TOKEN_RETORNO, lexema);
            if (strcmp(lexema, "constante") == 0) return criar_token(TOKEN_CONSTANTE, lexema);
            if (strcmp(lexema, "escolha") == 0) return criar_token(TOKEN_ESCOLHA, lexema);
            if (strcmp(lexema, "caso") == 0) return criar_token(TOKEN_CASO, lexema);
            if (strcmp(lexema, "padrao") == 0) return criar_token(TOKEN_PADRAO, lexema);

            if (strcmp(lexema, "funcao") == 0) return criar_token(TOKEN_FUNCAO, lexema);
            if (strcmp(lexema, "registro") == 0) return criar_token(TOKEN_REGISTRO, lexema);
            if (strcmp(lexema, "exibir") == 0) return criar_token(TOKEN_EXIBIR, lexema);
            if (strcmp(lexema, "ler") == 0 || strcmp(lexema, "leia") == 0 || strcmp(lexema, "entrada") == 0)
                return criar_token(TOKEN_LER, lexema);
            if (strcmp(lexema, "verdadeiro") == 0) return criar_token(TOKEN_VERDADEIRO, lexema);
            if (strcmp(lexema, "falso") == 0) return criar_token(TOKEN_FALSO, lexema);
            // 'e' permanece um identificador no léxico; o contexto decide entre variável e operador.
            if (strcmp(lexema, "ou") == 0 || strcmp(lexema, "OU") == 0) return criar_token(TOKEN_OU_LOGICO, lexema);
            if (strcmp(lexema, "nao") == 0 || strcmp(lexema, "NAO") == 0) return criar_token(TOKEN_NAO_LOGICO, lexema);

            // Suporte a 'usar' para módulos (Teste 68)
            if (strcmp(lexema, "usar") == 0) return criar_token(TOKEN_IDENTIFICADOR, lexema);

            // Palavras-chave da linguagem robusta (ownership, efeitos, blood test, modelos)
            if (strcmp(lexema, "efeitos") == 0) return criar_token(TOKEN_EFEITOS, lexema);
            if (strcmp(lexema, "prover") == 0) return criar_token(TOKEN_PROVER, lexema);
            if (strcmp(lexema, "blood") == 0) return criar_token(TOKEN_BLOOD, lexema);
            if (strcmp(lexema, "afirmar") == 0) return criar_token(TOKEN_AFIRMAR, lexema);
            if (strcmp(lexema, "mover") == 0) return criar_token(TOKEN_MOVER, lexema);
            if (strcmp(lexema, "emprestar") == 0) return criar_token(TOKEN_EMPRESTAR, lexema);
            if (strcmp(lexema, "unsafe") == 0) return criar_token(TOKEN_UNSAFE, lexema);
            if (strcmp(lexema, "modelo") == 0) return criar_token(TOKEN_MODELO, lexema);
            if (strcmp(lexema, "estado") == 0) return criar_token(TOKEN_ESTADO, lexema);
            if (strcmp(lexema, "transicao") == 0) return criar_token(TOKEN_TRANSICAO, lexema);
            if (strcmp(lexema, "quando") == 0) return criar_token(TOKEN_QUANDO, lexema);
            if (strcmp(lexema, "invariante") == 0) return criar_token(TOKEN_INVARIANTE, lexema);
            if (strcmp(lexema, "verificar") == 0) return criar_token(TOKEN_VERIFICAR, lexema);
            if (strcmp(lexema, "em") == 0) return criar_token(TOKEN_EM, lexema);

            return criar_token(TOKEN_IDENTIFICADOR, lexema);
        }

        // Números (Inteiros e Reais)
        if (isdigit(c)) {
            char lexema[256];
            int i = 0;
            lexema[i++] = (char)c;
            int eh_real = 0;
            int pontos = 0;
            while (1) {
                c = ler_c(arquivo);
                if (isdigit(c)) {
                    if (i < 255) lexema[i++] = (char)c;
                } else if (c == '.' && pontos == 0) {
                    int depois_ponto = ler_c(arquivo);
                    devolver_c(depois_ponto, arquivo);
                    if (isdigit(depois_ponto)) {
                        eh_real = 1;
                        pontos++;
                        if (i < 255) lexema[i++] = '.';
                    } else {
                        devolver_c(c, arquivo);
                        break;
                    }
                } else {
                    devolver_c(c, arquivo);
                    break;
                }
            }
            lexema[i] = '\0';
            return criar_token(eh_real ? TOKEN_VALOR_REAL : TOKEN_VALOR_INTEIRO, lexema);
        }

        // Strings
        if (c == '"') {
            char lexema[256];
            int i = 0;
            int fechado = 0;
            while ((c = ler_c(arquivo)) != EOF) {
                if (c == '"') {
                    fechado = 1;
                    break;
                }
                if (c == '\n') break;
                if (i < 255) lexema[i++] = (char)c;
            }
            lexema[i] = '\0';
            if (!fechado) return criar_token(TOKEN_ERRO, "Cadeia nao fechada");
            return criar_token(TOKEN_VALOR_CADEIA, lexema);
        }

        // Operadores Compostos e Simples
        switch (c) {
            case '=':
                if ((c = ler_c(arquivo)) == '=') return criar_token(TOKEN_IGUAL_IGUAL, "==");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_ATRIBUICAO, "=");
            case '!':
                if ((c = ler_c(arquivo)) == '=') return criar_token(TOKEN_DIFERENTE, "!=");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_NAO_LOGICO, "!");
            case '<':
                if ((c = ler_c(arquivo)) == '=') return criar_token(TOKEN_MENOR_IGUAL, "<=");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_MENOR, "<");
            case '>':
                if ((c = ler_c(arquivo)) == '=') return criar_token(TOKEN_MAIOR_IGUAL, ">=");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_MAIOR, ">");
            case '+':
                {
                    int prox = ler_c(arquivo);
                    if (prox == '+') return criar_token(TOKEN_MAIS_MAIS, "++");
                    if (prox == '=') return criar_token(TOKEN_MAIS_IGUAL, "+=");
                    devolver_c(prox, arquivo);
                    return criar_token(TOKEN_MAIS, "+");
                }
            case '-':
                {
                    int prox = ler_c(arquivo);
                    if (prox == '>') return criar_token(TOKEN_SETA, "->");
                    if (prox == '-') return criar_token(TOKEN_MENOS_MENOS, "--");
                    if (prox == '=') return criar_token(TOKEN_MENOS_IGUAL, "-= ");
                    devolver_c(prox, arquivo);
                    return criar_token(TOKEN_MENOS, "-");
                }
            case '*':
                if ((c = ler_c(arquivo)) == '=') return criar_token(TOKEN_ASTERISCO_IGUAL, "*= ");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_ASTERISCO, "*");
            case '/':
                if ((c = ler_c(arquivo)) == '=') return criar_token(TOKEN_BARRA_IGUAL, "/= ");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_BARRA, "/");
            case '%':
                if ((c = ler_c(arquivo)) == '=') return criar_token(TOKEN_PERCENTUAL_IGUAL, "%= ");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_PERCENTUAL, "%");
            case '.':
                if ((c = ler_c(arquivo)) == '.') return criar_token(TOKEN_PONTO_PONTO, "..");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_PONTO, ".");
            case ',': return criar_token(TOKEN_VIRGULA, ",");
            case ';': return criar_token(TOKEN_PONTO_VIRGULA, ";");
            case ':': return criar_token(TOKEN_DOIS_PONTOS, ":");
            case '(': return criar_token(TOKEN_ABRE_PARENTESES, "(");
            case ')': return criar_token(TOKEN_FECHA_PARENTESES, ")");
            case '{': return criar_token(TOKEN_ABRE_CHAVE, "{");
            case '}': return criar_token(TOKEN_FECHA_CHAVE, "}");
            case '[': return criar_token(TOKEN_ABRE_COLCHETE, "[");
            case ']': return criar_token(TOKEN_FECHA_COLCHETE, "]");
            case '&':
                if ((c = ler_c(arquivo)) == '&') return criar_token(TOKEN_E_LOGICO, "&&");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_E_COMERCIAL, "&");
            case '|':
                if ((c = ler_c(arquivo)) == '|') return criar_token(TOKEN_OU_LOGICO, "||");
                devolver_c(c, arquivo);
                return criar_token(TOKEN_ERRO, "Operador '|' invalido");
        }

        return criar_token(TOKEN_ERRO, "Caractere desconhecido");
    }

    coluna_inicio_token = coluna_atual;
    return criar_token(TOKEN_EOF, "EOF");
}

const char* tipo_token_para_string(TipoToken tipo) {
    switch (tipo) {
        case TOKEN_INICIO: return "inicio";
        case TOKEN_INTEIRO: return "inteiro";
        case TOKEN_REAL: return "real";
        case TOKEN_CADEIA: return "cadeia";
        case TOKEN_LOGICO: return "logico";
        case TOKEN_VAZIO: return "vazio";
        case TOKEN_SE: return "se";
        case TOKEN_SENAO: return "senao";
        case TOKEN_ENQUANTO: return "enquanto";
        case TOKEN_PARA: return "para";
        case TOKEN_DE: return "de";
        case TOKEN_ATE: return "ate";
        case TOKEN_RETORNO: return "retorne";
        case TOKEN_FUNCAO: return "funcao";
        case TOKEN_REGISTRO: return "registro";
        case TOKEN_EXIBIR: return "exibir";
        case TOKEN_LER: return "ler";
        case TOKEN_VERDADEIRO: return "verdadeiro";
        case TOKEN_FALSO: return "falso";
        case TOKEN_EFEITOS: return "efeitos";
        case TOKEN_PROVER: return "prover";
        case TOKEN_BLOOD: return "blood";
        case TOKEN_AFIRMAR: return "afirmar";
        case TOKEN_MOVER: return "mover";
        case TOKEN_EMPRESTAR: return "emprestar";
        case TOKEN_UNSAFE: return "unsafe";
        case TOKEN_MODELO: return "modelo";
        case TOKEN_ESTADO: return "estado";
        case TOKEN_TRANSICAO: return "transicao";
        case TOKEN_QUANDO: return "quando";
        case TOKEN_INVARIANTE: return "invariante";
        case TOKEN_VERIFICAR: return "verificar";
        case TOKEN_EM: return "em";
        case TOKEN_PONTO_PONTO: return "..";
        case TOKEN_IDENTIFICADOR: return "IDENTIFICADOR";
        case TOKEN_VALOR_INTEIRO: return "VALOR_INTEIRO";
        case TOKEN_VALOR_REAL: return "VALOR_REAL";
        case TOKEN_VALOR_CADEIA: return "VALOR_CADEIA";
        case TOKEN_IGUAL_IGUAL: return "==";
        case TOKEN_ATRIBUICAO: return "=";
        case TOKEN_MAIS_MAIS: return "++";
        case TOKEN_MENOS_MENOS: return "--";
        case TOKEN_PERCENTUAL: return "%";
        case TOKEN_NOVA_LINHA: return "NOVA_LINHA";
        case TOKEN_EOF: return "EOF";
        default: return "DESCONHECIDO";
    }
}
