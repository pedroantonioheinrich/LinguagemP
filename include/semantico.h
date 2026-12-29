#ifndef SEMANTICO_H
#define SEMANTICO_H

#include "lexico.h"
#include "efeitos.h"

/* --- Descricao de tipo usada pela analise semantica --- */
typedef struct {
    TipoToken tipo;             /* TOKEN_INTEIRO, TOKEN_REAL, TOKEN_CADEIA, TOKEN_LOGICO, TOKEN_VAZIO, TOKEN_REGISTRO ou TOKEN_ERRO */
    char tipo_registro[100];    /* Nome do registro, quando tipo == TOKEN_REGISTRO */
    int dimensoes;              /* Quantidade de colchetes na declaracao */
    int nivel_ponteiro;         /* Quantidade de '*' na declaracao */
    int eh_constante;           /* Declarado com 'constante' */
    int tem_refinamento;        /* Restricao de intervalo {min..max} */
    double ref_min;
    double ref_max;
    int tem_valor_constante;    /* Valor numerico conhecido em tempo de compilacao */
    double valor_constante;
} TipoInfo;

/* --- Informacoes de funcao (usuario ou nativa) --- */
typedef struct {
    char nome[128];
    TipoInfo retorno;
    int n_params;
    TipoInfo params[16];
    int eh_nativa;
    int linha;
    unsigned efeitos;           /* Mascara EFX_* declarada pela funcao */
} FuncaoInfo;

/* --- Controle de diagnostico e fonte --- */
void semantico_definir_fonte(const char* caminho);
void semantico_diagnosticos_verbose(int ativo);
void semantico_diagnosticos_quiet(int ativo);
void semantico_diagnosticos_cor(int ativo);
void semantico_erro(int linha, int coluna, const char* codigo, const char* formato, ...);
void semantico_resetar_erros(void);
int semantico_quantidade_erros(void);

/* --- Escopos --- */
int semantico_entrar_escopo(void);
void semantico_sair_escopo(void);
int semantico_escopo_atual(void);

/* --- Simbolos --- */
void semantico_declarar(const char* nome, TipoInfo info, int linha);
void semantico_adicionar(const char* nome, TipoToken tipo, int escopo);
void semantico_adicionar_com_tipo_reg(const char* nome, const char* tipo_reg, int escopo);
int semantico_existe_nome(const char* nome);
TipoInfo semantico_obter_info(const char* nome);
TipoToken semantico_obter_tipo(const char* nome);
int semantico_obter_escopo(const char* nome, int escopo_atual);
int semantico_obter_dimensoes(const char* nome);
int semantico_eh_matriz(const char* nome);
int semantico_eh_ponteiro(const char* nome);
int semantico_obter_nivel_ponteiro(const char* nome);
int semantico_eh_constante(const char* nome);
void semantico_marcar_ponteiro(const char* nome);
void semantico_marcar_matriz(const char* nome, int dimensoes);
void semantico_marcar_constante(const char* nome);
void semantico_limpar_escopo(int escopo);
int semantico_validar_identificador(const char* nome, int linha);

/* --- Registros (structs) --- */
void semantico_definir_registro(const char* nome);
int semantico_existe_registro(const char* nome);
void semantico_adicionar_campo_ao_reg(const char* nome_reg, const char* nome_campo, TipoToken tipo);
void semantico_adicionar_info_campo_ao_reg(const char* nome_reg, const char* nome_campo, TipoInfo info);
TipoToken semantico_obter_tipo_campo(const char* nome_var, const char* nome_campo);
TipoInfo semantico_obter_info_campo(const char* nome_var, const char* nome_campo);
TipoInfo semantico_validar_campo(const char* nome_var, const char* nome_campo, int linha);
TipoInfo semantico_validar_campo_registro(const char* nome_reg, const char* nome_campo, int linha);

/* --- Funcoes --- */
void semantico_instalar_nativas(void);
void semantico_adicionar_funcao(const char* nome);
void semantico_registrar_funcao(FuncaoInfo info);
int semantico_existe_funcao(const char* nome);
TipoInfo semantico_obter_funcao(const char* nome);
FuncaoInfo* semantico_obter_funcao_mutavel(const char* nome);
TipoInfo semantico_validar_chamada(const char* nome, int n_args, const TipoInfo* args, int linha);
void semantico_iniciar_funcao(const char* nome);
void semantico_finalizar_funcao(void);
void semantico_validar_retorno(TipoInfo valor, int linha);
int semantico_dentro_funcao(void);

/* --- Regras de tipos e pilha de inferencia de expressoes --- */
TipoInfo semantico_tipo_primitivo(TipoToken tipo);
TipoInfo semantico_tipo_inteiro(void);
TipoInfo semantico_tipo_real(void);
TipoInfo semantico_tipo_cadeia(void);
TipoInfo semantico_tipo_logico(void);
TipoInfo semantico_tipo_erro(void);
int semantico_eh_tipo_valido(TipoInfo info);
int semantico_eh_numerico(TipoInfo info);
int semantico_tipos_compativeis(TipoInfo destino, TipoInfo origem, int promover_numerico);
TipoInfo semantico_inferir_operacao(TipoInfo esq, TipoInfo dir, TipoToken op, int linha);
const char* semantico_tipo_para_texto(TipoInfo info);

int semantico_expr_marcar(void);
void semantico_expr_empilhar(TipoInfo info);
TipoInfo semantico_expr_resultado_desde(int marcador);
TipoInfo semantico_ultimo_tipo_expr(void);

/* --- Efeitos tipados --- */
void semantico_efeitos_declarar(unsigned mascara);
unsigned semantico_efeitos_funcao_atual(void);
void semantico_validar_efeito(unsigned necessario, int linha);
void semantico_entrar_teste(void);
void semantico_sair_teste(void);
int semantico_dentro_teste(void);

/* --- Ownership e emprestimos (sem lifetimes, sem unsafe) --- */
void semantico_mover(const char* nome, int linha);
void semantico_emprestar(const char* nome, int linha);
void semantico_validar_uso_seguro(const char* nome, int linha);
void semantico_validar_mutacao_segura(const char* nome, int linha);
void semantico_validar_retorno_emprestimo(const char* nome, int linha);
void semantico_devolver_emprestimos_do_escopo(int escopo);

/* --- Tipos de refinamento --- */
TipoInfo semantico_refinar(TipoInfo base, double minimo, double maximo);
int semantico_valor_satisfeito(TipoInfo info, double valor);
void semantico_validar_refinamento(TipoInfo destino, TipoInfo origem,
                                  const char* contexto, const char* codigo, int linha);
int semantico_precisa_guarda(TipoInfo destino, TipoInfo origem);

#endif
