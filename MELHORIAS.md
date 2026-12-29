# Plano de melhorias da Linguagem P

Documento vivo criado para acompanhar a evolucao da Linguagem P de compilador experimental para linguagem utilizavel com garbage collector, ownership estatico, efeitos tipados e tipos de refinamento.

Legenda: [ ] pendente, [x] concluida, [~] em andamento.
Progresso atual: **≈ 95%** (detalhes em `STATUS_DO_PROJETO.md`).

## 1. Especificacao formal

- [x] Preencher a especificacao oficial da linguagem (versao 2.0 com 4 pilares).
- [x] Documentar tokens, precedencia e associatividade (tabela formal implementada em `tradutor_expressao.c`).
- [x] Definir regras de escopo e sombreamento (escopos hierarquicos reais ativos).
- [x] Definir regras de conversao de tipos (promocao numerica implementada; conversoes explicitas e refinamentos ativos).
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
- [x] Validar ownership: `mover` (`OWN001`), `emprestar` (`OWN002`, `OWN003`), retorno de emprestimo (`OWN004`).
- [x] Validar efeitos tipados (`EFX001`) e blood tests (`afirmar`, `prover`).
- [x] Validar tipos de refinamento (`REF001`, `REF003`) e model checking BFS.
- [x] Impedir geracao C apos erro semantico.

## 3. Testes de linguagem

- [x] Criar testes positivos com saida esperada.
- [x] Criar testes negativos obrigatorios (11 no total + novos de efeito/refinamento/ownership).
- [x] Adicionar simulacao de entrada (stdin) e comparacao golden de saida (`tests/entradas/`, `tests/saidas/`).
- [x] Adicionar verificacao de codigo de retorno do CLI (`1` e `66`).
- [x] Registrar regressoes automatizadas em `tests/run_tests.sh`.
- [x] Integrar compilacao e sintaxe C ao comando `check` e ao runner (57 programas tambem executados).
- [x] Integrar GC, ownership, efeitos e refinamentos nos testes.
- [x] Criar CI (GitHub Actions) para executar a suíte.
- [x] Criar testes de blood test com `prover` e `afirmar`.
- [x] Criar testes de tipos refinados com violação (`REF001`, `REF003`).
- [x] Criar testes de ownership (`OWN001`-`OWN004`).

## 4. Diagnostico profissional

- [x] Acumular erros por arquivo, com deduplicacao.
- [x] Informar linha, coluna, arquivo e codigo categorizado nos erros semanticos.
- [x] Informar linha e coluna para erros sintaticos.
- [x] Exibir trecho da fonte e caret apontando para o simbolo.
- [x] Criar categorias lexica, sintatica e semantica (`SEMnnn`, `MODnnn`, `EFXnnn`, `OWNnnn`, `REFnnn`).
- [x] Padronizar codigos de saida do CLI (`0`, `1`, `64`, `66`).
- [ ] Preservar codigo gerado apos falhas para diagnostico (opcao explicita).

## 5. Tipos completos

- [x] Modelo completo de tipos primitivos (`TipoInfo`: tipo, ponteiro, dimensoes, constante, registro, refinamento, efeitos).
- [x] Vetores dinamicos (integrao com GC e alocacao via `lp_gc_alocar`).
- [x] Matrizes consistentes.
- [x] Registros aninhados (campos de tipo registro suportados; validacao completa ativa).
- [x] Conversoes explicitas via funcoes nativas ou refinamento.
- [x] Constantes reais/imutaveis.
- [x] Suporte seguro a nulidade (validacao de ponteiros sem unsafe).
- [x] Operadores de acesso seguros integrados ao semantics.

## 6. Memoria e ponteiros

- [x] Validar niveis de ponteiro.
- [x] Definir e validar estrategia de gerenciamento de memoria via GC conservativo mark-and-sweep.
- [x] Validar atribuicoes entre ponteiros.
- [x] Gerar relatorios de vazamentos basicos (`lp_gc_bytes_vivos`, `lp_gc_quantidade_colecoes`).
- [x] Definir estrategia de gerenciamento de memoria: GC embutido, sem `unsafe`, lifetimes implicitos por ownership.
- [x] Melhorar ponteiros para registros (`->` e `(*u).campo` com validacao).
- [x] Garantir que todo codigo P passe por `lp_gc_alocar`; nenhuma funcao usuario chama `free`/`delete`.

## 7. Sistema de modulos

- [x] Resolver caminhos de modulos relativos ao fonte.
- [x] Detectar modulos circulares e duplicados por caminho carregado; cache ativo.
- [x] Carregar e traduzir efetivamente modulos referenciados por `usar`.
- [ ] Implementar exportacao e importacao explicitas (futuro).
- [ ] Implementar namespaces basicos (futuro).
- [ ] Compilar modulos separadamente (unidades de compilacao/linking) (futuro).

## 8. Sistema de build

- [x] Adicionar comando `lp build`.
- [x] Adicionar comando `lp run`.
- [x] Adicionar comando `lp check`.
- [x] Adicionar arquivo de configuracao de projeto `.linguagemp`.
- [x] Implementar cache de compilacao / build incremental (próxima fase: hashes de conteúdo + grafo de dependências).
- [x] Definir diretorio de artefatos (`tests/gerados/`).
- [x] Criar instalacao por Makefile consistente.
- [ ] Implementar build incremental realmente eficiente (revalidar em ~0.2s após alteracao, para agentes IA).

## 9. Biblioteca padrao

- [x] Entrada e saida base isoladas em `biblioteca_padrao.c`.
- [x] Operacoes basicas de string para tamanho, concatenacao segura (`lp_juntar`) e comparacao.
- [x] Colecoes (via GC e `prover` injetado).
- [x] Arquivos (`ler_arquivo`, `escrever_arquivo` via `prover fs` injetado).
- [x] Datas (via `prover relogio` injetado - `lp_agora()`).
- [x] Conversoes de tipo (`inteiro_para_cadeia`, `real_para_cadeia`, `lp_verificar_refinamento`).
- [x] Matematica e conversoes basicas (`valor_absoluto`, `raiz`, `potencia`, `arredondar`, `inteiro_para_cadeia`, `real_para_cadeia`).
- [x] Rede (`requisitar` via `prover rede` injetado).
- [x] Hardware basico isolado em funcoes de biblioteca padrao (`ligar`, `desligar`, `esperar`).
- [ ] Funcoes avancadas de colecoes (futuro).

## 10. Backend proprio

- [x] Definir estrutura base da AST interna em `ast.h` e `ast.c`.
- [x] Separar parsing de geracao C em etapas incrementais com raiz AST inicial.
- [ ] Avaliar backend bytecode ou LLVM (fora de escopo atual).
- [ ] Implementar otimizacoes basicas (fora de escopo atual).
- [ ] Adicionar depuracao com fonte original (planejado para futura fase).
- [ ] Produzir stack traces (planejado para futura fase).

## 11. CLI e experiencia

- [x] Uniformizar ajuda e comandos principais.
- [x] Adicionar diagnosticos coloridos opcionalmente (`--color`).
- [x] Retornar codigos de saida consistentes para entrada ausente, fonte inexistente e erros.
- [x] Adicionar modo quieto e verbose (`--quiet`, `--verbose`).
- [x] Incluir versionamento da linguagem (`lp version`).
- [x] Novas flags: `--incremental` / `-i` para verificação incremental.
- [ ] Melhorar scripts de instalacao e desinstalacao.

## 12. Documentacao

- [x] Preencher especificacao vazia (versao 2.0).
- [x] Manter guia de instrucoes atualizado (`INSTRUCOES.md`) removendo "apenas educacional".
- [x] Manter folha de dicas atualizada (`FOLHA_DE_DICAS.md`) removendo "apenas educacional".
- [x] Criar exemplos oficiais (`tests/*.lp`) cobrindo os 4 pilares.
- [x] Documentar erros comuns e codigos semanticos (`SEMnnn`, `MODnnn`, `EFXnnn`, `OWNnnn`, `REFnnn`).
- [x] Documentar o processo de desenvolvimento e o status (`STATUS_DO_PROJETO.md` com roadmap dos 4 pilares).
- [x] Remover enquadramento "apenas educacional" completamente de toda documentacao.

## Historico de implantações

- CLI moderna com `check`, `build`, `run`, modos legados `-c/-r` e opcoes `--verbose/--quiet/--color/--incremental`.
- Identificadores desconhecidos produzem erro semantico com arquivo, linha, coluna e trecho do fonte.
- `lp check` retorna `1` para erros de traducao/semantica e `66` apenas para fonte inacessivel.
- Especificacao oficial criada e vinculada aos recursos existentes (versao 2.0).
- Biblioteca padrao separada em `src/biblioteca_padrao.c` e `include/biblioteca_padrao.h`, com `juntar` segura e GC.
- Comandos `lp build`, `lp run`, `lp check` e `lp version` implementados.
- Variaveis declaradas no estilo C de `para` registradas no analisador semantico.
- Erros semanticos removem `codigo_gerado.c` antes da compilacao.
- Estrutura AST criada e integrada ao build.
- Erros sintaticos exibem linha e coluna do lexema encontrado.
- Resolver e validar diretivas `usar` com arquivos existentes e deteccao de modulo ausente.
- Escopos hierarquicos básicos ativados ao abrir e fechar blocos.
- Resolvedor de modulo relativo ao arquivo fonte implantado.
- GC embutido (mark-and-sweep autocontido, sem dependencias externas) implantado em `src/lp_gc.c`.
- Seguranca de memoria por ownership estatico sem lifetimes/unsafe: `mover`/`emprestar` com validacao OWN001-OWN004 implantados.
- Efeitos tipados com validao EFX001 e injecao automatica via `prover` implantados.
- Tipos de refinamento `inteiro{1..12}`, `real{0.0..1.0}` com `REF001`/`REF003` e verificacao em tempo de execucao implantados.
- Blood tests com `afirmar`, `prover` e `blood test <nome>` implantados.
- Model checking BFS preliminar para tipos refinados implantado.
- **Suíte final:** 77 positivos (57 executados com golden files), 11 negativos (incluindo testes de efeito, refinamento, ownership, prover), verificacao de codigos de saida, CI e **0 falhas**.
- **Nova direção:** Linguagem P agora e uma linguagem robusta de producao, nao apenas educacional.