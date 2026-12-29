#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include "semantico.h"
#include "logs.h"

extern int linha_atual;
extern int coluna_atual;

#define MAX_TABELA 8192
#define MAX_REGISTROS 256
#define MAX_CAMPOS 32
#define MAX_ESCOPOS 256
#define MAX_FUNCOES 512
#define MAX_EXPR 2048

typedef struct {
    char nome[100];
    TipoInfo info;
} Campo;

typedef struct {
    char nome[100];
    Campo campos[MAX_CAMPOS];
    int qtd_campos;
} Registro;

typedef struct {
    char nome[128];
    TipoInfo info;
    int escopo;
    int linha;
} Simbolo;

typedef struct {
    int id;
    int pai;
} Escopo;

static Simbolo tabela[MAX_TABELA];
static int qtd_simbolos = 0;

static Registro registros[MAX_REGISTROS];
static int qtd_registros = 0;

static Escopo pilha_escopos[MAX_ESCOPOS];
static int qtd_escopos = 0;
static int proximo_id_escopo = 1;

static FuncaoInfo funcoes[MAX_FUNCOES];
static int qtd_funcoes = 0;

static TipoInfo pilha_expr[MAX_EXPR];
static int qtd_expr = 0;

static int quantidade_erros_semanticos = 0;
static char caminho_fonte[512] = "arquivo.lp";
static int verbose_diagnostics = 0;
static int quiet_diagnostics = 0;
static int color_diagnostics = 0;

/* Evita repetir o mesmo diagnostico quando o mesmo no e visitado por mais de um tradutor */
#define MAX_DIAG 512
typedef struct {
    int linha;
    int coluna;
    char codigo[16];
    char mensagem[256];
} Diagnostico;
static Diagnostico diagnosticos[MAX_DIAG];
static int qtd_diagnosticos = 0;

/* Funcao atualmente em analise (para validacao de retorno) */
static char funcao_atual[128] = "";
static TipoInfo retorno_atual;
static int dentro_de_funcao = 0;

static TipoInfo tipo_vazio(void) {
    TipoInfo t;
    memset(&t, 0, sizeof(t));
    t.tipo = TOKEN_VAZIO;
    return t;
}

TipoInfo semantico_tipo_erro(void) {
    TipoInfo t;
    memset(&t, 0, sizeof(t));
    t.tipo = TOKEN_ERRO;
    return t;
}

TipoInfo semantico_tipo_inteiro(void) {
    TipoInfo t = semantico_tipo_erro();
    t.tipo = TOKEN_INTEIRO;
    return t;
}

TipoInfo semantico_tipo_real(void) {
    TipoInfo t = semantico_tipo_erro();
    t.tipo = TOKEN_REAL;
    return t;
}

TipoInfo semantico_tipo_cadeia(void) {
    TipoInfo t = semantico_tipo_erro();
    t.tipo = TOKEN_CADEIA;
    return t;
}

TipoInfo semantico_tipo_logico(void) {
    TipoInfo t = semantico_tipo_erro();
    t.tipo = TOKEN_LOGICO;
    return t;
}

TipoInfo semantico_tipo_primitivo(TipoToken tipo) {
    TipoInfo t = semantico_tipo_erro();
    t.tipo = tipo;
    return t;
}

const char* semantico_tipo_para_texto(TipoInfo info) {
    switch (info.tipo) {
        case TOKEN_INTEIRO: return info.nivel_ponteiro ? "ponteiro para inteiro" : "inteiro";
        case TOKEN_REAL: return info.nivel_ponteiro ? "ponteiro para real" : "real";
        case TOKEN_CADEIA: return "cadeia";
        case TOKEN_LOGICO: return info.nivel_ponteiro ? "ponteiro para logico" : "logico";
        case TOKEN_VAZIO: return "vazio";
        case TOKEN_REGISTRO: return info.tipo_registro[0] ? info.tipo_registro : "registro";
        default: return "desconhecido";
    }
}

int semantico_eh_tipo_valido(TipoInfo info) {
    return info.tipo != TOKEN_ERRO;
}

int semantico_eh_numerico(TipoInfo info) {
    return (info.tipo == TOKEN_INTEIRO || info.tipo == TOKEN_REAL) &&
           info.nivel_ponteiro == 0 && info.dimensoes == 0;
}

/* --- Diagnostico --- */

void semantico_definir_fonte(const char* caminho) {
    if (caminho) snprintf(caminho_fonte, sizeof(caminho_fonte), "%s", caminho);
}

void semantico_diagnosticos_verbose(int ativo) {
    verbose_diagnostics = ativo;
}

void semantico_diagnosticos_quiet(int ativo) {
    quiet_diagnostics = ativo;
}

void semantico_diagnosticos_cor(int ativo) {
    color_diagnostics = ativo;
}

void semantico_erro(int linha, int coluna, const char* codigo, const char* formato, ...) {
    char mensagem[1024];
    va_list args;
    va_start(args, formato);
    vsnprintf(mensagem, sizeof(mensagem), formato, args);
    va_end(args);

    if (linha <= 0) linha = linha_atual;

    /* Quando a coluna nao e fornecida, localiza o simbolo citado na mensagem
       dentro da linha correspondente do fonte para posicionar o caret. */
    if (coluna <= 0) {
        coluna = coluna_atual;
        const char* aspas = strchr(mensagem, '\'');
        if (aspas) {
            const char* fim = strchr(aspas + 1, '\'');
            if (fim && fim > aspas + 1) {
                char alvo[128];
                size_t len = (size_t)(fim - aspas - 1);
                if (len < sizeof(alvo)) {
                    memcpy(alvo, aspas + 1, len);
                    alvo[len] = '\0';
                    FILE* f = fopen(caminho_fonte, "r");
                    if (f) {
                        int l = 1;
                        char trecho[1024];
                        while (fgets(trecho, sizeof(trecho), f)) {
                            if (l == linha) {
                                char* pos = strstr(trecho, alvo);
                                if (pos) coluna = (int)(pos - trecho) + 1;
                                break;
                            }
                            l++;
                        }
                        fclose(f);
                    }
                }
            }
        }
    }

    const char* cod = codigo ? codigo : "SEM001";
    for (int i = 0; i < qtd_diagnosticos; i++) {
        if (diagnosticos[i].linha == linha && diagnosticos[i].coluna == coluna &&
            strcmp(diagnosticos[i].codigo, cod) == 0 &&
            strcmp(diagnosticos[i].mensagem, mensagem) == 0) {
            return;
        }
    }
    if (qtd_diagnosticos < MAX_DIAG) {
        diagnosticos[qtd_diagnosticos].linha = linha;
        diagnosticos[qtd_diagnosticos].coluna = coluna;
        strncpy(diagnosticos[qtd_diagnosticos].codigo, cod, sizeof(diagnosticos[qtd_diagnosticos].codigo) - 1);
        diagnosticos[qtd_diagnosticos].codigo[sizeof(diagnosticos[qtd_diagnosticos].codigo) - 1] = '\0';
        strncpy(diagnosticos[qtd_diagnosticos].mensagem, mensagem,
                sizeof(diagnosticos[qtd_diagnosticos].mensagem) - 1);
        diagnosticos[qtd_diagnosticos].mensagem[sizeof(diagnosticos[qtd_diagnosticos].mensagem) - 1] = '\0';
        qtd_diagnosticos++;
    }

    if (!quiet_diagnostics) {
        if (color_diagnostics) {
            fprintf(stderr, "\033[1;31mErro Semantico\033[0m [\033[1;33m%s\033[0m] %s:%d:%d: %s\n",
                    cod, caminho_fonte, linha, coluna, mensagem);
        } else {
            fprintf(stderr, "Erro Semantico [%s] %s:%d:%d: %s\n",
                    cod, caminho_fonte, linha, coluna, mensagem);
        }

        /* Trecho da fonte, quando disponivel */
        FILE* fonte = fopen(caminho_fonte, "r");
        if (fonte) {
            int linha_atual_leitura = 1;
            int c;
            char trecho[512];
            int pos = 0;
            while ((c = fgetc(fonte)) != EOF) {
                if (c == '\n') {
                    if (linha_atual_leitura == linha) {
                        trecho[pos] = '\0';
                        fprintf(stderr, "  %4d | %s\n", linha, trecho);
                        fprintf(stderr, "       | %*s^\n", coluna > 0 ? coluna - 1 : 0, "");
                        break;
                    }
                    linha_atual_leitura++;
                    pos = 0;
                } else if (linha_atual_leitura == linha && pos < (int)sizeof(trecho) - 1) {
                    trecho[pos++] = (char)c;
                }
            }
            fclose(fonte);
        }

        if (verbose_diagnostics) {
            fprintf(stderr, "  [ contexto: escopo=%d, funcao=%s ]\n",
                    semantico_escopo_atual(), funcao_atual[0] ? funcao_atual : "<global>");
        }
    }

    quantidade_erros_semanticos++;
}

void semantico_resetar_erros(void) {
    qtd_simbolos = 0;
    qtd_registros = 0;
    qtd_escopos = 0;
    proximo_id_escopo = 1;
    qtd_funcoes = 0;
    qtd_expr = 0;
    qtd_diagnosticos = 0;
    quantidade_erros_semanticos = 0;
    funcao_atual[0] = '\0';
    retorno_atual = tipo_vazio();
    dentro_de_funcao = 0;
    semantico_instalar_nativas();
}

int semantico_quantidade_erros(void) {
    return quantidade_erros_semanticos;
}

/* --- Escopos --- */

int semantico_entrar_escopo(void) {
    if (qtd_escopos >= MAX_ESCOPOS) {
        semantico_erro(linha_atual, coluna_atual, "SEM001", "limite de escopos excedido");
        return 0;
    }
    int pai = qtd_escopos > 0 ? pilha_escopos[qtd_escopos - 1].id : 0;
    int id = proximo_id_escopo++;
    pilha_escopos[qtd_escopos].id = id;
    pilha_escopos[qtd_escopos].pai = pai;
    qtd_escopos++;
    return id;
}

void semantico_sair_escopo(void) {
    if (qtd_escopos > 0) qtd_escopos--;
}

int semantico_escopo_atual(void) {
    return qtd_escopos > 0 ? pilha_escopos[qtd_escopos - 1].id : 0;
}

static int escopo_pai_de(int id) {
    if (id == 0) return -1;
    for (int i = qtd_escopos - 1; i >= 0; i--) {
        if (pilha_escopos[i].id == id) return pilha_escopos[i].pai;
    }
    return 0;
}

/* --- Simbolos --- */

static int indice_simbolo_no_escopo(const char* nome, int escopo) {
    for (int i = qtd_simbolos - 1; i >= 0; i--) {
        if (tabela[i].escopo == escopo && strcmp(tabela[i].nome, nome) == 0) return i;
    }
    return -1;
}

static int indice_simbolo_visivel(const char* nome) {
    int escopo = semantico_escopo_atual();
    while (escopo >= 0) {
        int idx = indice_simbolo_no_escopo(nome, escopo);
        if (idx >= 0) return idx;
        escopo = escopo_pai_de(escopo);
    }
    return -1;
}

void semantico_declarar(const char* nome, TipoInfo info, int linha) {
    if (!nome || !nome[0]) return;
    int escopo = semantico_escopo_atual();

    if (indice_simbolo_no_escopo(nome, escopo) >= 0) {
        semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM002",
                       "redeclaracao de '%s' no mesmo escopo", nome);
        return;
    }
    if (semantico_existe_funcao(nome)) {
        semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM002",
                       "'%s' ja foi declarado como funcao", nome);
        return;
    }
    if (qtd_simbolos >= MAX_TABELA) {
        P_LOG_ERRO("Erro Semantico: Tabela de simbolos cheia!");
        return;
    }
    strncpy(tabela[qtd_simbolos].nome, nome, sizeof(tabela[qtd_simbolos].nome) - 1);
    tabela[qtd_simbolos].nome[sizeof(tabela[qtd_simbolos].nome) - 1] = '\0';
    tabela[qtd_simbolos].info = info;
    tabela[qtd_simbolos].escopo = escopo;
    tabela[qtd_simbolos].linha = linha > 0 ? linha : linha_atual;
    qtd_simbolos++;

    #ifdef DEBUG
    printf("[SEMANTIC-ADD] '%s' tipo=%s escopo=%d ponteiro=%d dims=%d\n",
           nome, semantico_tipo_para_texto(info), escopo, info.nivel_ponteiro, info.dimensoes);
    #endif
}

void semantico_adicionar(const char* nome, TipoToken tipo, int escopo_desejado) {
    (void)escopo_desejado;
    semantico_declarar(nome, semantico_tipo_primitivo(tipo), linha_atual);
}

void semantico_adicionar_com_tipo_reg(const char* nome, const char* tipo_reg, int escopo_desejado) {
    (void)escopo_desejado;
    TipoInfo info = semantico_tipo_erro();
    info.tipo = TOKEN_REGISTRO;
    if (tipo_reg) {
        strncpy(info.tipo_registro, tipo_reg, sizeof(info.tipo_registro) - 1);
    }
    semantico_declarar(nome, info, linha_atual);
}

int semantico_existe_nome(const char* nome) {
    if (!nome) return 0;
    return indice_simbolo_visivel(nome) >= 0 ||
           semantico_existe_funcao(nome) ||
           semantico_existe_registro(nome);
}

TipoInfo semantico_obter_info(const char* nome) {
    if (!nome) return semantico_tipo_erro();
    int idx = indice_simbolo_visivel(nome);
    if (idx >= 0) return tabela[idx].info;
    int f = -1;
    for (int i = qtd_funcoes - 1; i >= 0; i--) {
        if (strcmp(funcoes[i].nome, nome) == 0) { f = i; break; }
    }
    if (f >= 0) {
        TipoInfo info = funcoes[f].retorno;
        info.eh_constante = 0;
        return info;
    }
    return semantico_tipo_erro();
}

TipoToken semantico_obter_tipo(const char* nome) {
    return semantico_obter_info(nome).tipo;
}

int semantico_obter_escopo(const char* nome, int escopo_atual) {
    (void)escopo_atual;
    int idx = indice_simbolo_visivel(nome);
    return idx >= 0 ? tabela[idx].escopo : -1;
}

int semantico_obter_dimensoes(const char* nome) {
    return semantico_obter_info(nome).dimensoes;
}

int semantico_eh_matriz(const char* nome) {
    return semantico_obter_dimensoes(nome) > 0;
}

int semantico_obter_nivel_ponteiro(const char* nome) {
    return semantico_obter_info(nome).nivel_ponteiro;
}

int semantico_eh_ponteiro(const char* nome) {
    return semantico_obter_nivel_ponteiro(nome) > 0;
}

int semantico_eh_constante(const char* nome) {
    int idx = indice_simbolo_visivel(nome);
    return idx >= 0 ? tabela[idx].info.eh_constante : 0;
}

static void alterar_info(const char* nome, void (*alterar)(TipoInfo*)) {
    int idx = indice_simbolo_visivel(nome);
    if (idx >= 0) alterar(&tabela[idx].info);
}

static void marcar_ptr(TipoInfo* info) { info->nivel_ponteiro++; }
static void marcar_const(TipoInfo* info) { info->eh_constante = 1; }

void semantico_marcar_ponteiro(const char* nome) {
    alterar_info(nome, marcar_ptr);
}

void semantico_marcar_constante(const char* nome) {
    alterar_info(nome, marcar_const);
}

void semantico_marcar_matriz(const char* nome, int dimensoes) {
    int idx = indice_simbolo_visivel(nome);
    if (idx >= 0) tabela[idx].info.dimensoes = dimensoes;
}

void semantico_limpar_escopo(int escopo) {
    (void)escopo; /* Escopos sao pilha dinamica; nao ha limpeza manual. */
}

int semantico_validar_identificador(const char* nome, int linha) {
    if (!nome || !nome[0]) return 0;
    if (strcmp(nome, "e") == 0 || strcmp(nome, "E") == 0 ||
        strcmp(nome, "ou") == 0 || strcmp(nome, "OU") == 0 ||
        strcmp(nome, "nao") == 0 || strcmp(nome, "NAO") == 0 ||
        strcmp(nome, "exibir_alerta") == 0 || strcmp(nome, "lp_exibir_alerta") == 0) {
        return 1;
    }
    if (semantico_existe_nome(nome)) return 1;

    semantico_erro(linha > 0 ? linha : linha_atual, 0, "SEM003",
                   "identificador '%s' nao declarado", nome);
    return 0;
}

/* --- Registros --- */

void semantico_definir_registro(const char* nome) {
    if (!nome || semantico_existe_registro(nome)) return;
    if (qtd_registros >= MAX_REGISTROS) return;
    memset(&registros[qtd_registros], 0, sizeof(Registro));
    strncpy(registros[qtd_registros].nome, nome, sizeof(registros[qtd_registros].nome) - 1);
    qtd_registros++;
}

int semantico_existe_registro(const char* nome) {
    if (!nome) return 0;
    for (int i = 0; i < qtd_registros; i++) {
        if (strcmp(registros[i].nome, nome) == 0) return 1;
    }
    return 0;
}

void semantico_adicionar_info_campo_ao_reg(const char* nome_reg, const char* nome_campo, TipoInfo info) {
    for (int i = 0; i < qtd_registros; i++) {
        if (strcmp(registros[i].nome, nome_reg) == 0) {
            if (registros[i].qtd_campos < MAX_CAMPOS) {
                int pos = registros[i].qtd_campos;
                strncpy(registros[i].campos[pos].nome, nome_campo, sizeof(registros[i].campos[pos].nome) - 1);
                registros[i].campos[pos].info = info;
                registros[i].qtd_campos++;
            } else {
                semantico_erro(linha_atual, coluna_atual, "SEM004",
                               "limite de campos excedido no registro '%s'", nome_reg);
            }
            return;
        }
    }
}

void semantico_adicionar_campo_ao_reg(const char* nome_reg, const char* nome_campo, TipoToken tipo) {
    semantico_adicionar_info_campo_ao_reg(nome_reg, nome_campo, semantico_tipo_primitivo(tipo));
}

TipoInfo semantico_obter_info_campo(const char* nome_var, const char* nome_campo) {
    TipoInfo var = semantico_obter_info(nome_var);
    TipoInfo erro = semantico_tipo_erro();
    if (var.tipo != TOKEN_REGISTRO || var.tipo_registro[0] == '\0') return erro;
    for (int i = 0; i < qtd_registros; i++) {
        if (strcmp(registros[i].nome, var.tipo_registro) == 0) {
            for (int j = 0; j < registros[i].qtd_campos; j++) {
                if (strcmp(registros[i].campos[j].nome, nome_campo) == 0)
                    return registros[i].campos[j].info;
            }
        }
    }
    return erro;
}

TipoToken semantico_obter_tipo_campo(const char* nome_var, const char* nome_campo) {
    return semantico_obter_info_campo(nome_var, nome_campo).tipo;
}

TipoInfo semantico_validar_campo_registro(const char* nome_reg, const char* nome_campo, int linha) {
    if (!nome_reg || !nome_campo) return semantico_tipo_erro();
    for (int i = 0; i < qtd_registros; i++) {
        if (strcmp(registros[i].nome, nome_reg) == 0) {
            for (int j = 0; j < registros[i].qtd_campos; j++) {
                if (strcmp(registros[i].campos[j].nome, nome_campo) == 0)
                    return registros[i].campos[j].info;
            }
            semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM005",
                           "registro '%s' nao possui o campo '%s'", nome_reg, nome_campo);
            return semantico_tipo_erro();
        }
    }
    semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM005",
                   "tipo de registro '%s' nao foi definido", nome_reg);
    return semantico_tipo_erro();
}

TipoInfo semantico_validar_campo(const char* nome_var, const char* nome_campo, int linha) {
    TipoInfo info = semantico_obter_info_campo(nome_var, nome_campo);
    if (info.tipo == TOKEN_ERRO) {
        TipoInfo var = semantico_obter_info(nome_var);
        if (var.tipo != TOKEN_REGISTRO) {
            semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM005",
                           "'%s' nao e um registro e nao possui campo '%s'", nome_var, nome_campo);
        } else {
            semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM005",
                           "registro '%s' nao possui o campo '%s'", var.tipo_registro, nome_campo);
        }
    }
    return info;
}

/* --- Funcoes --- */

void semantico_instalar_nativas(void) {
    struct { const char* nome; TipoInfo retorno; int n; TipoInfo params[3]; } nativas[] = {
        {"ligar",          semantico_tipo_primitivo(TOKEN_VAZIO), 1, {semantico_tipo_inteiro()}},
        {"desligar",       semantico_tipo_primitivo(TOKEN_VAZIO), 1, {semantico_tipo_inteiro()}},
        {"esperar",        semantico_tipo_primitivo(TOKEN_VAZIO), 1, {semantico_tipo_inteiro()}},
        {"lp_exibir_alerta", semantico_tipo_primitivo(TOKEN_VAZIO), 1, {semantico_tipo_cadeia()}},
        {"tamanho_texto",  semantico_tipo_inteiro(),              1, {semantico_tipo_cadeia()}},
        {"juntar",         semantico_tipo_cadeia(),              2, {semantico_tipo_cadeia(), semantico_tipo_cadeia()}},
        {"iguais",         semantico_tipo_logico(),               2, {semantico_tipo_cadeia(), semantico_tipo_cadeia()}},
        {"valor_absoluto", semantico_tipo_inteiro(),              1, {semantico_tipo_inteiro()}},
        {"raiz",           semantico_tipo_real(),                 1, {semantico_tipo_real()}},
        {"potencia",       semantico_tipo_real(),                 2, {semantico_tipo_real(), semantico_tipo_inteiro()}},
        {"arredondar",     semantico_tipo_inteiro(),              1, {semantico_tipo_real()}},
        {"inteiro_para_cadeia", semantico_tipo_cadeia(),          1, {semantico_tipo_inteiro()}},
        {"real_para_cadeia",    semantico_tipo_cadeia(),          1, {semantico_tipo_real()}},
    };
    for (size_t i = 0; i < sizeof(nativas) / sizeof(nativas[0]); i++) {
        FuncaoInfo f;
        memset(&f, 0, sizeof(f));
        strncpy(f.nome, nativas[i].nome, sizeof(f.nome) - 1);
        f.retorno = nativas[i].retorno;
        f.n_params = nativas[i].n;
        for (int p = 0; p < nativas[i].n; p++) f.params[p] = nativas[i].params[p];
        f.eh_nativa = 1;
        semantico_registrar_funcao(f);
    }
}

void semantico_registrar_funcao(FuncaoInfo info) {
    for (int i = 0; i < qtd_funcoes; i++) {
        if (strcmp(funcoes[i].nome, info.nome) == 0) {
            if (!funcoes[i].eh_nativa) {
                semantico_erro(info.linha > 0 ? info.linha : linha_atual, coluna_atual, "SEM006",
                               "funcao '%s' ja foi declarada", info.nome);
            }
            return;
        }
    }
    if (qtd_funcoes >= MAX_FUNCOES) return;
    funcoes[qtd_funcoes++] = info;
}

void semantico_adicionar_funcao(const char* nome) {
    FuncaoInfo f;
    memset(&f, 0, sizeof(f));
    if (nome) strncpy(f.nome, nome, sizeof(f.nome) - 1);
    f.retorno = tipo_vazio();
    f.linha = linha_atual;
    semantico_registrar_funcao(f);
}

int semantico_existe_funcao(const char* nome) {
    if (!nome) return 0;
    for (int i = 0; i < qtd_funcoes; i++) {
        if (strcmp(funcoes[i].nome, nome) == 0) return 1;
    }
    return 0;
}

static int indice_funcao(const char* nome) {
    if (!nome) return -1;
    for (int i = qtd_funcoes - 1; i >= 0; i--) {
        if (strcmp(funcoes[i].nome, nome) == 0) return i;
    }
    return -1;
}

TipoInfo semantico_obter_funcao(const char* nome) {
    int idx = indice_funcao(nome);
    return idx >= 0 ? funcoes[idx].retorno : semantico_tipo_erro();
}

FuncaoInfo* semantico_obter_funcao_mutavel(const char* nome) {
    int idx = indice_funcao(nome);
    return idx >= 0 ? &funcoes[idx] : NULL;
}

int semantico_tipos_compativeis(TipoInfo destino, TipoInfo origem, int promover_numerico) {
    if (destino.tipo == TOKEN_ERRO || origem.tipo == TOKEN_ERRO) return 1;
    if (destino.tipo == TOKEN_VAZIO || origem.tipo == TOKEN_VAZIO) return 0;
    if (destino.nivel_ponteiro != origem.nivel_ponteiro) {
        /* ponteiro para registro aceita o registro correspondente via & */
        return 0;
    }
    if (destino.dimensoes > 0 || origem.dimensoes > 0) {
        return destino.tipo == origem.tipo;
    }
    if (destino.tipo == origem.tipo) {
        if (destino.tipo == TOKEN_REGISTRO && strcmp(destino.tipo_registro, origem.tipo_registro) != 0)
            return 0;
        return 1;
    }
    if (promover_numerico && semantico_eh_numerico(destino) && semantico_eh_numerico(origem)) {
        return 1;
    }
    /* Em C, logico e representado por 0/1: permite intercambio com inteiro */
    if (promover_numerico &&
        ((destino.tipo == TOKEN_INTEIRO && origem.tipo == TOKEN_LOGICO) ||
         (destino.tipo == TOKEN_LOGICO && origem.tipo == TOKEN_INTEIRO))) {
        return 1;
    }
    return 0;
}

TipoInfo semantico_validar_chamada(const char* nome, int n_args, const TipoInfo* args, int linha) {
    int idx = indice_funcao(nome);
    if (idx < 0) {
        semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM007",
                       "chamada a funcao '%s' nao declarada", nome ? nome : "<desconhecida>");
        return semantico_tipo_erro();
    }
    FuncaoInfo* f = &funcoes[idx];
    if (n_args != f->n_params) {
        semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM008",
                       "funcao '%s' espera %d argumento(s), mas recebeu %d", f->nome, f->n_params, n_args);
    } else {
        for (int i = 0; i < n_args && i < 16; i++) {
            int promover = 1;
            if (f->eh_nativa &&
                (strcmp(f->nome, "ligar") == 0 || strcmp(f->nome, "desligar") == 0 ||
                 strcmp(f->nome, "esperar") == 0)) {
                promover = 0; /* pino/tempo de hardware exige inteiro exato */
            }
            if (!semantico_tipos_compativeis(f->params[i], args[i], promover)) {
                semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM009",
                               "argumento %d de '%s': esperado %s, obtido %s",
                               i + 1, f->nome, semantico_tipo_para_texto(f->params[i]),
                               semantico_tipo_para_texto(args[i]));
            }
        }
    }
    return f->retorno;
}

void semantico_iniciar_funcao(const char* nome) {
    strncpy(funcao_atual, nome ? nome : "", sizeof(funcao_atual) - 1);
    funcao_atual[sizeof(funcao_atual) - 1] = '\0';
    dentro_de_funcao = 1;
    retorno_atual = semantico_obter_funcao(nome);
}

void semantico_finalizar_funcao(void) {
    dentro_de_funcao = 0;
    funcao_atual[0] = '\0';
    retorno_atual = tipo_vazio();
}

int semantico_dentro_funcao(void) {
    return dentro_de_funcao;
}

void semantico_validar_retorno(TipoInfo valor, int linha) {
    if (!dentro_de_funcao) return;
    if (retorno_atual.tipo == TOKEN_VAZIO) {
        if (valor.tipo != TOKEN_ERRO && valor.tipo != TOKEN_VAZIO) {
            semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM010",
                           "funcao '%s' e vazio, mas retorna %s",
                           funcao_atual, semantico_tipo_para_texto(valor));
        }
        return;
    }
    if (valor.tipo == TOKEN_VAZIO) {
        semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM010",
                       "funcao '%s' deve retornar %s",
                       funcao_atual, semantico_tipo_para_texto(retorno_atual));
        return;
    }
    if (!semantico_tipos_compativeis(retorno_atual, valor, 1)) {
        semantico_erro(linha > 0 ? linha : linha_atual, coluna_atual, "SEM010",
                       "funcao '%s' deveria retornar %s, mas retorna %s",
                       funcao_atual, semantico_tipo_para_texto(retorno_atual),
                       semantico_tipo_para_texto(valor));
    }
}

/* --- Regras de operadores --- */

TipoInfo semantico_inferir_operacao(TipoInfo esq, TipoInfo dir, TipoToken op, int linha) {
    int erro_operando = (esq.tipo == TOKEN_ERRO || dir.tipo == TOKEN_ERRO);
    if (erro_operando) return semantico_tipo_erro();

    switch (op) {
        case TOKEN_MAIS:
            if (semantico_eh_numerico(esq) && semantico_eh_numerico(dir)) {
                return (esq.tipo == TOKEN_REAL || dir.tipo == TOKEN_REAL)
                    ? semantico_tipo_real() : semantico_tipo_inteiro();
            }
            if (esq.tipo == TOKEN_CADEIA && dir.tipo == TOKEN_CADEIA)
                return semantico_tipo_cadeia();
            semantico_erro(linha, coluna_atual, "SEM011",
                           "operador '+' nao suportado entre %s e %s",
                           semantico_tipo_para_texto(esq), semantico_tipo_para_texto(dir));
            return semantico_tipo_erro();

        case TOKEN_MENOS:
        case TOKEN_ASTERISCO:
        case TOKEN_BARRA:
        case TOKEN_MAIS_IGUAL:
        case TOKEN_MENOS_IGUAL:
        case TOKEN_ASTERISCO_IGUAL:
        case TOKEN_BARRA_IGUAL:
            if (semantico_eh_numerico(esq) && semantico_eh_numerico(dir)) {
                return (esq.tipo == TOKEN_REAL || dir.tipo == TOKEN_REAL)
                    ? semantico_tipo_real() : semantico_tipo_inteiro();
            }
            semantico_erro(linha, coluna_atual, "SEM011",
                           "operador aritmetico nao suportado entre %s e %s",
                           semantico_tipo_para_texto(esq), semantico_tipo_para_texto(dir));
            return semantico_tipo_erro();

        case TOKEN_PERCENTUAL:
        case TOKEN_PERCENTUAL_IGUAL:
            if (esq.tipo == TOKEN_INTEIRO && dir.tipo == TOKEN_INTEIRO)
                return semantico_tipo_inteiro();
            semantico_erro(linha, coluna_atual, "SEM011",
                           "operador '%%' exige operandos inteiros, obtidos %s e %s",
                           semantico_tipo_para_texto(esq), semantico_tipo_para_texto(dir));
            return semantico_tipo_erro();

        case TOKEN_IGUAL_IGUAL:
        case TOKEN_DIFERENTE:
        case TOKEN_MENOR:
        case TOKEN_MAIOR:
        case TOKEN_MENOR_IGUAL:
        case TOKEN_MAIOR_IGUAL:
            if (semantico_eh_numerico(esq) && semantico_eh_numerico(dir)) return semantico_tipo_logico();
            if ((semantico_eh_numerico(esq) || esq.tipo == TOKEN_LOGICO) &&
                (semantico_eh_numerico(dir) || dir.tipo == TOKEN_LOGICO) &&
                (op == TOKEN_IGUAL_IGUAL || op == TOKEN_DIFERENTE)) return semantico_tipo_logico();
            if (esq.tipo == TOKEN_CADEIA && dir.tipo == TOKEN_CADEIA) return semantico_tipo_logico();
            semantico_erro(linha, coluna_atual, "SEM011",
                           "comparacao invalida entre %s e %s",
                           semantico_tipo_para_texto(esq), semantico_tipo_para_texto(dir));
            return semantico_tipo_erro();

        case TOKEN_E_LOGICO:
        case TOKEN_OU_LOGICO:
            if ((esq.tipo == TOKEN_LOGICO || esq.tipo == TOKEN_INTEIRO) &&
                (dir.tipo == TOKEN_LOGICO || dir.tipo == TOKEN_INTEIRO))
                return semantico_tipo_logico();
            semantico_erro(linha, coluna_atual, "SEM011",
                           "operador logico exige valores logicos/inteiros, obtidos %s e %s",
                           semantico_tipo_para_texto(esq), semantico_tipo_para_texto(dir));
            return semantico_tipo_erro();

        case TOKEN_NAO_LOGICO:
            return semantico_tipo_logico();

        default:
            return semantico_tipo_erro();
    }
}

/* --- Pilha de inferencia de expressoes --- */

int semantico_expr_marcar(void) {
    return qtd_expr;
}

void semantico_expr_empilhar(TipoInfo info) {
    if (qtd_expr < MAX_EXPR) pilha_expr[qtd_expr++] = info;
}

TipoInfo semantico_expr_resultado_desde(int marcador) {
    if (marcador < 0 || marcador >= qtd_expr) {
        qtd_expr = marcador > 0 ? marcador : 0;
        return semantico_tipo_erro();
    }
    TipoInfo resultado = pilha_expr[qtd_expr - 1];
    qtd_expr = marcador;
    return resultado;
}

TipoInfo semantico_ultimo_tipo_expr(void) {
    if (qtd_expr <= 0) return semantico_tipo_erro();
    return pilha_expr[qtd_expr - 1];
}
