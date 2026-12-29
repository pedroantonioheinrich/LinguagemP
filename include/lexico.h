#ifndef LEXICO_H
#define LEXICO_H

#include <stdio.h>

typedef enum {
    // Palavras-chave
    TOKEN_INICIO,
    TOKEN_FIM,
    TOKEN_INTEIRO,
    TOKEN_REAL,
    TOKEN_CADEIA,
    TOKEN_LOGICO,
    TOKEN_VAZIO,
    TOKEN_SE,
    TOKEN_SENAO,
    TOKEN_ENQUANTO,
    TOKEN_PARA,
    TOKEN_DE,           // Adicionado para: para (i de 1 ate 10)
    TOKEN_ATE,          // Adicionado para: para (i de 1 ate 10)
    TOKEN_RETORNO,
    TOKEN_CONSTANTE,
    TOKEN_ESCOLHA,
    TOKEN_CASO,
    TOKEN_PADRAO,
    TOKEN_FUNCAO,
    TOKEN_REGISTRO,
    TOKEN_EXIBIR,
    TOKEN_LER,
    TOKEN_VERDADEIRO,
    TOKEN_FALSO,

    // Seguranca, efeitos, testes e verificacao formal
    TOKEN_EFEITOS,
    TOKEN_PROVER,
    TOKEN_BLOOD,
    TOKEN_AFIRMAR,
    TOKEN_MOVER,
    TOKEN_EMPRESTAR,
    TOKEN_UNSAFE,
    TOKEN_MODELO,
    TOKEN_ESTADO,
    TOKEN_TRANSICAO,
    TOKEN_QUANDO,
    TOKEN_INVARIANTE,
    TOKEN_VERIFICAR,
    TOKEN_EM,
    TOKEN_PONTO_PONTO,

    // Operadores e Pontuação
    TOKEN_ATRIBUICAO,       // =
    TOKEN_MAIS,             // +
    TOKEN_MENOS,            // -
    TOKEN_ASTERISCO,        // *
    TOKEN_BARRA,            // /
    TOKEN_PERCENTUAL,       // % (Adicionado para teste 28.lp)
    TOKEN_MAIS_MAIS,        // ++ 
    TOKEN_MENOS_MENOS,      // -- (Adicionado para testes 1.lp, 48.lp)
    TOKEN_MAIS_IGUAL,
    TOKEN_MENOS_IGUAL,
    TOKEN_ASTERISCO_IGUAL,
    TOKEN_BARRA_IGUAL,
    TOKEN_PERCENTUAL_IGUAL,
    TOKEN_E_COMERCIAL,      // &
    TOKEN_PONTO,            // .
    TOKEN_SETA,             // ->
    TOKEN_VIRGULA,          // ,
    TOKEN_PONTO_VIRGULA,    // ;
    TOKEN_DOIS_PONTOS,      // :
    TOKEN_ABRE_PARENTESES,  // (
    TOKEN_FECHA_PARENTESES, // )
    TOKEN_ABRE_CHAVE,       // {
    TOKEN_FECHA_CHAVE,      // }
    TOKEN_ABRE_COLCHETE,    // [
    TOKEN_FECHA_COLCHETE,   // ]
    
    // Operadores Relacionais e Lógicos
    TOKEN_IGUAL_IGUAL,      // ==
    TOKEN_DIFERENTE,        // !=
    TOKEN_MENOR,            // <
    TOKEN_MAIOR,            // >
    TOKEN_MENOR_IGUAL,      // <=
    TOKEN_MAIOR_IGUAL,      // >=
    TOKEN_E_LOGICO,         // "e" ou "&&"
    TOKEN_OU_LOGICO,        // "ou" ou "||"
    TOKEN_NAO_LOGICO,       // "nao" ou "!"

    // Literais e Identificadores
    TOKEN_IDENTIFICADOR,
    TOKEN_VALOR_INTEIRO,
    TOKEN_VALOR_REAL,
    TOKEN_VALOR_CADEIA,

    // Controle
    TOKEN_NOVA_LINHA,
    TOKEN_ERRO,
    TOKEN_EOF
} TipoToken;

typedef struct {
    TipoToken tipo;
    char lexema[256];
    int linha;
    int coluna;
} Token;

// --- PROTÓTIPOS ---

Token proximo_token(FILE* arquivo);
const char* tipo_token_para_string(TipoToken tipo);

#endif