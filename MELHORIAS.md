# Plano de melhorias da Linguagem P

Documento vivo criado para acompanhar a evolucao da Linguagem P de compilador experimental para linguagem utilizavel.

Legenda: [ ] pendente, [x] concluida, [~] em andamento.

## 1. Especificacao formal

- [x] Preencher a especificacao oficial da linguagem.
- [ ] Documentar tokens, precedencia e associatividade.
- [ ] Definir regras de escopo e sombreamento.
- [ ] Definir regras de conversao de tipos.
- [ ] Definir comportamento de erros e ponto e virgula.

## 2. Analise semantica real

- [~] Validar variaveis em escopos: pilha básica implantada em blocos, tabela hierárquica completa pendente.
- [x] Validar uso de variaveis nao declaradas.
- [~] Validar tipos em atribuicoes e argumentos em casos basicos.
- [ ] Validar funcoes duplicadas e chamadas existentes.
- [ ] Validar tipos de retorno.
- [ ] Validar campos de registro.
- [ ] Validar desreferencia e atribuicao de ponteiros.
- [x] Impedir geracao C apos erro semantico na validacao principal.

## 3. Testes de linguagem

- [x] Criar testes positivos com saida esperada.
- [x] Criar testes negativos obrigatorios.
- [ ] Adicionar simulacao de entrada.
- [ ] Adicionar verificacao de codigo de retorno.
- [x] Registrar regressoes automatizadas em `tests/run_tests.sh`.
- [x] Integrar compilacao e sintaxe C ao comando `check` e ao runner.

## 4. Diagnostico profissional

- [~] Acumular erros por arquivo.
- [x] Informar linha para erros semanticos iniciais.
- [x] Informar linha e coluna para erros sintaticos.
- [~] Exibir trecho da fonte em erros sintaticos principais.
- [ ] Criar categorias lexica, sintatica e semantica.
- [ ] Padronizar codigos de saida do CLI.
- [ ] Preservar codigo gerado apos falhas para diagnostico.

## 5. Tipos completos

- [ ] Modelo completo de tipos primitivos.
- [ ] Vetores dinamicos.
- [ ] Matrizes consistentes.
- [ ] Registros aninhados.
- [ ] Conversoes explicitas.
- [ ] Constantes reais.
- [ ] Suporte seguro a nulidade.
- [ ] Operadores de acesso seguros.

## 6. Memoria e ponteiros

- [ ] Validar niveis de ponteiro.
- [ ] Definir e validar ponteiro nulo.
- [ ] Validar atribuicoes entre ponteiros.
- [ ] Gerar relatorios de vazamentos basicos.
- [ ] Definir estrategia de gerenciamento de memoria.
- [ ] Melhorar ponteiros para registros.

## 7. Sistema de modulos

- [x] Resolver caminhos de modulos.
- [~] Detectar modulos circulares e duplicados por caminho carregado; cache básico ativo.
- [ ] Implementar exportacao e importacao.
- [ ] Criar namespaces basicos.
- [ ] Compilar modulos separadamente.
- [~] Implementar cache basico de caminhos em `modulos.c`.

## 8. Sistema de build

- [x] Adicionar comando `lp build`.
- [x] Adicionar comando `lp run`.
- [x] Adicionar comando `lp check`.
- [ ] Adicionar arquivo de configuracao de projeto.
- [ ] Implementar cache de compilacao.
- [ ] Definir diretorio de artefatos.
- [ ] Criar instalacao por Makefile consistente.

## 9. Biblioteca padrao

- [x] Entrada e saida base isoladas em `biblioteca_padrao.c`.
- [x] Operacoes basicas de string para tamanho, concatenacao e comparacao.
- [ ] Colecoes.
- [ ] Arquivos.
- [ ] Datas.
- [ ] Conversoes de tipo.
- [ ] Matematica.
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
- [ ] Adicionar diagnosticos coloridos opcionalmente.
- [x] Retornar codigos de saida consistentes para entrada ausente, fonte inexistente e erros.
- [ ] Adicionar modo quieto e verbose.
- [ ] Melhorar scripts de instalacao e desinstalacao.
- [ ] Incluir versionamento da linguagem.

## 12. Documentacao

- [x] Preencher especificacao vazia.
- [ ] Manter guia de instrucoes atualizado.
- [ ] Manter folha de dicas atualizada.
- [ ] Criar exemplos oficiais.
- [ ] Documentar erros comuns.
- [ ] Documentar o processo de desenvolvimento.

## Historico de implantações

- CLI moderna com `check`, `build`, `run` e modos legados `-c/-r`.
- Identificadores desconhecidos agora produzem erro semantico com linha.
- `lp check` retorna codigo de erro sem executar GCC na ausencia de fonte.
- Especificacao oficial criada e vinculada aos recursos existentes.
- Runner regressivo criado com 76 programas positivos e 3 negativos.
- Biblioteca padrao separada em `src/biblioteca_padrao.c` e `include/biblioteca_padrao.h`.
- Comandos `lp build`, `lp run`, `lp check` e `lp version` implementados.
- Identificadores de operadores textuais `e`, `ou` e `nao` reconhecidos pela semantica.
- Variaveis declaradas no estilo C de `para` registradas no analizador semantico.
- Erros semanticos removem `codigo_gerado.c` antes da compilacao.
- Suíte final: 76 programas positivos, 3 negativos esperados, nenhuma falha.
- Biblioteca padrão compilada separadamente e ligada ao backend C.
- Estrutura AST criada e integrada ao build.
- Erros sintáticos exibem linha e coluna do lexema encontrado.
- Resolver e validar diretivas `usar` com arquivos existentes e detecção de módulos ausentes.
- Estrutura AST base integrada ao build e inicializada em cada análise.
- Escopos hierárquicos básicos ativados ao abrir e fechar blocos.
- Resolvedor de módulos relativo ao arquivo fonte implantado.
- Suíte ampliada: 77 programas positivos, 3 negativos, nenhuma falha.
