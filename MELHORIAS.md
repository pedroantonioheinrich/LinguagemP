# Plano de melhorias da Linguagem P

Documento vivo criado para acompanhar a evolucao da Linguagem P de compilador experimental para linguagem utilizavel.

Legenda: [ ] pendente, [x] concluida, [~] em andamento.
Progresso atual: **≈ 89%** (detalhes em `STATUS_DO_PROJETO.md`).

## 1. Especificacao formal

- [x] Preencher a especificacao oficial da linguagem.
- [~] Documentar tokens, precedencia e associatividade (precedencia implementada em `tradutor_expressao.c`; tabela formal pendente).
- [x] Definir regras de escopo e sombreamento (escopos hierarquicos reais ativos).
- [~] Definir regras de conversao de tipos (promocao numerica implementada; conversoes explicitas pendentes).
- [x] Definir comportamento de erros e ponto e virgula.

## 2. Analise semantica real

- [x] Validar variaveis em escopos com pilha hierarquica e sombreamento.
- [x] Validar uso de variaveis nao declaradas (`SEM003`).
- [x] Validar tipos em atribuicoes, inicializacoes, operadores, indices e argumentos.
- [x] Validar funcoes duplicadas e chamadas existentes (`SEM006`, `SEM007`, `SEM008`).
- [x] Validar tipos de retorno (`SEM010`).
- [x] Validar campos de registro e acessos `.` / `->` (`SEM005`).
- [x] Validar desreferencia, niveis de ponteiro e atribuicao de ponteiros.
- [x] Validar imutabilidade de constantes (`SEM016`).
- [x] Impedir geracao C apos erro semantico.

## 3. Testes de linguagem

- [x] Criar testes positivos com saida esperada.
- [x] Criar testes negativos obrigatorios (11 no total).
- [x] Adicionar simulacao de entrada (stdin) e comparacao golden de saida (`tests/entradas/`, `tests/saidas/`).
- [x] Adicionar verificacao de codigo de retorno do CLI (`1` e `66`).
- [x] Registrar regressoes automatizadas em `tests/run_tests.sh`.
- [x] Integrar compilacao e sintaxe C ao comando `check` e ao runner (57 programas tambem executados).
- [x] Criar CI (GitHub Actions) para executar a suíte.

## 4. Diagnostico profissional

- [x] Acumular erros por arquivo, com deduplicacao.
- [x] Informar linha, coluna, arquivo e codigo categorizado nos erros semanticos.
- [x] Informar linha e coluna para erros sintaticos.
- [x] Exibir trecho da fonte e caret apontando para o simbolo.
- [x] Criar categorias lexica, sintatica e semantica (`SEMnnn`, `MODnnn`).
- [x] Padronizar códigos de saida do CLI (`0`, `1`, `64`, `66`).
- [ ] Preservar codigo gerado apos falhas para diagnostico (opcao explicita).

## 5. Tipos completos

- [x] Modelo completo de tipos primitivos (`TipoInfo`: tipo, ponteiro, dimensoes, constante, registro).
- [ ] Vetores dinamicos.
- [x] Matrizes consistentes.
- [~] Registros aninhados (campos de tipo registro suportados; validacao completa pendente).
- [ ] Conversoes explicitas.
- [x] Constantes reais/imutaveis.
- [ ] Suporte seguro a nulidade.
- [ ] Operadores de acesso seguros.

## 6. Memoria e ponteiros

- [x] Validar niveis de ponteiro.
- [ ] Definir e validar ponteiro nulo.
- [x] Validar atribuicoes entre ponteiros.
- [ ] Gerar relatorios de vazamentos basicos.
- [ ] Definir estrategia de gerenciamento de memoria.
- [x] Melhorar ponteiros para registros (`->` e `(*u).campo`).

## 7. Sistema de modulos

- [x] Resolver caminhos de modulos relativos ao fonte.
- [x] Detectar modulos circulares e duplicados por caminho carregado; cache ativo.
- [x] Carregar e traduzir efetivamente modulos referenciados por `usar`.
- [ ] Implementar exportacao e importacao explicitas.
- [ ] Criar namespaces basicos.
- [ ] Compilar modulos separadamente (unidades de compilacao/linking).

## 8. Sistema de build

- [x] Adicionar comando `lp build`.
- [x] Adicionar comando `lp run`.
- [x] Adicionar comando `lp check`.
- [ ] Adicionar arquivo de configuracao de projeto.
- [ ] Implementar cache de compilacao / build incremental.
- [ ] Definir diretorio de artefatos.
- [ ] Criar instalacao por Makefile consistente.

## 9. Biblioteca padrao

- [x] Entrada e saida base isoladas em `biblioteca_padrao.c`.
- [x] Operacoes basicas de string para tamanho, concatenacao segura (`lp_juntar`) e comparacao.
- [ ] Colecoes.
- [ ] Arquivos.
- [ ] Datas.
- [ ] Conversoes de tipo.
- [x] Matematica e conversoes basicas (`valor_absoluto`, `raiz`, `potencia`, `arredondar`, `inteiro_para_cadeia`, `real_para_cadeia`).
- [ ] Rede.
- [ ] Sistema operacional.
- [x] Hardware basico isolado em funcoes de biblioteca padrao.

## 10. Backend proprio

- [x] Definir estrutura base da AST interna em `ast.h` e `ast.c`.
- [~] Separar parsing de geracao C em etapas incrementais com raiz AST inicial.
- [ ] Avaliar backend bytecode ou LLVM.
- [ ] Implementar otimizacoes basicas.
- [ ] Adicionar depuracao com fonte original.
- [ ] Produzir stack traces.

## 11. CLI e experiencia

- [x] Uniformizar ajuda e comandos principais.
- [x] Adicionar diagnosticos coloridos opcionalmente (`--color`).
- [x] Retornar códigos de saida consistentes para entrada ausente, fonte inexistente e erros.
- [x] Adicionar modo quieto e verbose (`--quiet`, `--verbose`).
- [ ] Melhorar scripts de instalacao e desinstalacao.
- [x] Incluir versionamento da linguagem (`lp version`).

## 12. Documentacao

- [x] Preencher especificacao vazia.
- [x] Manter guia de instrucoes atualizado (`INSTRUCOES.md`).
- [x] Manter folha de dicas atualizada (`FOLHA_DE_DICAS.md`).
- [x] Criar exemplos oficiais (`tests/*.lp`).
- [x] Documentar erros comuns e codigos semanticos.
- [x] Documentar o processo de desenvolvimento e o status (`STATUS_DO_PROJETO.md`).

## Historico de implantações

- CLI moderna com `check`, `build`, `run`, modos legados `-c/-r` e opcoes `--verbose/--quiet/--color`.
- Identificadores desconhecidos produzem erro semantico com arquivo, linha, coluna e trecho do fonte.
- `lp check` retorna `1` para erros de traducao/semantica e `66` apenas para fonte inacessivel.
- Especificacao oficial criada e vinculada aos recursos existentes.
- Biblioteca padrao separada em `src/biblioteca_padrao.c` e `include/biblioteca_padrao.h`, com `juntar` segura.
- Comandos `lp build`, `lp run`, `lp check` e `lp version` implementados.
- Variaveis declaradas no estilo C de `para` registradas no analisador semantico.
- Erros semanticos removem `codigo_gerado.c` antes da compilacao.
- Estrutura AST criada e integrada ao build.
- Erros sintaticos exibem linha e coluna do lexema encontrado.
- Resolver e validar diretivas `usar` com arquivos existentes e detecção de módulos ausentes.
- Escopos hierárquicos básicos ativados ao abrir e fechar blocos.
- Resolvedor de módulos relativo ao arquivo fonte implantado.
- Suíte ampliada: 77 programas positivos, 3 negativos, nenhuma falha.
- **Fase de conclusão do núcleo:** motor semantico reescrito (`TipoInfo`, `FuncaoInfo`, escopos, inferencia e diagnósticos `SEMnnn`), tradutores integrados, `constante` imutavel, validacao de chamadas/retornos/campos/ponteiros, `(*u).id` corrigido e `tests/6.lp` passou a falhar como esperado.
- **Modulos reais:** `usar` carrega e traduz modulos antes do fonte principal, com cache e deteccao de ciclos; `tests/24.lp` usa `tests/utils.lp` corretamente.
- **Lexico e diagnostico:** coluna corrigida após lookahead/comentarios, caret aponta para o simbolo citado, deduplicacao de erros e cores opcionais.
- **Runtime:** `juntar` agora aloca novo buffer via `lp_juntar`, eliminando escrita em literais.
- **Biblioteca padrao ampliada:** funcoes matematicas e de conversao declaradas no semantico e compiladas com `-lm`; `ler_dados` aloca o texto lido e `senao` emite `else` corretamente.
- **Suíte final:** 77 positivos (57 executados com golden files), 11 negativos, verificacao de códigos de saida, CI e **0 falhas**.
