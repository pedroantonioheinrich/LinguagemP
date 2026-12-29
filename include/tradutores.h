#ifndef TRADUTORES_H
#define TRADUTORES_H

#include "lexico.h"
#include "semantico.h"

// --- FUNÇÕES DE SUPORTE (Definidas no sintatico.c) ---
void proximo();
void consumir(TipoToken tipo, const char* mensagem);
void bloco(); // Adicionado para permitir que tradutores chamem sub-blocos
Token espiar();

// --- MODULO: FORMATADOR (formatador_c.c) ---
void formatador_finalizar_instrucao();
void formatador_quebrar_linha();
void formatador_indentar();

// --- MODULO: VARIAVEIS (tradutor_variavel.c) ---
void traduzir_declaracao_variavel();
void traduzir_declaracao_variavel_constante(int eh_constante);
TipoInfo traduzir_declaracao_variavel_opcao(int eh_constante, int registrar_simbolo);
TipoInfo traduzir_acesso_identificador(const char* nome, int linha);
TipoInfo traduzir_tipo_acesso(const char* nome, TipoInfo base);
void traduzir_refinamento_opcional(TipoInfo* info);
void traduzir_guarda_refinamento(TipoInfo info, const char* nome, int linha);

// --- MODULO: EXPRESSOES (tradutor_expressao.c) ---
void traduzir_expressao_ate(TipoToken limitador);
TipoInfo traduzir_expressao_tipada(TipoToken limitador);
void traduzir_operador(TipoToken tipo);
TipoInfo traduzir_chamada_funcao(const char* nome, int linha);
void traduzir_argumento_funcao(int* quantidade, TipoInfo* tipos);

// --- MODULO: STRINGS E E/S (tradutor_string.c) ---
void traduzir_comando_exibir();
void traduzir_literal_cadeia(const char* texto);

// --- MODULO: FLUXO (tradutor_fluxo.c) ---
void traduzir_inicio_se();
void traduzir_inicio_enquanto();
void traduzir_abrir_bloco();
void traduzir_fechar_bloco();

// --- MODULO: REGISTROS (tradutor_registro.c) ---
void traduzir_definicao_registro();
void traduzir_acesso_membro();

// --- MODULO: FUNCOES (tradutor_funcao.c) ---
void traduzir_declaracao_funcao();
void traduzir_comando_retorno();

#endif
