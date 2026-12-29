# Status do Projeto - Linguagem P

> Atualizado em 2026-12-28, após a segunda fase de conclusão do compilador.
> Evidência: `make clean && make` (sem avisos/erros) e `bash tests/run_tests.sh` → **Positivos: 77 (57 executados) | Negativos: 11 | Falhas: 0**.

## Progresso geral: **≈ 89%**

| Área | Peso | Progresso | Situação |
|---|---:|---:|---|
| Núcleo léxico/sintático/tradução | 25% | 92% | Pipeline completo, correções de ponteiros/registros/expressões/`senao` |
| Análise semântica e escopos | 25% | 92% | Tipos, escopos aninhados, funções, retornos, campos, constantes e diagnósticos |
| Módulos (`usar`) | 10% | 65% | Carregamento real, cache por caminho e detecção de ciclo; sem namespaces/compilação separada |
| CLI e diagnósticos | 10% | 92% | Códigos de saída, `--verbose`, `--quiet`, `--color`, trecho do fonte e caret |
| Biblioteca padrão / runtime | 10% | 80% | `juntar`/`ler_dados` seguras, matemática e conversões; faltam arquivos/coleções/datas |
| Testes automatizados | 10% | 95% | `check` + 57 programas executados com golden files + 11 negativos + CI |
| Documentação alinhada | 10% | 95% | README, INSTRUCOES, MELHORIAS, FOLHA_DE_DICAS e especificação atualizados |
| **Total ponderado** | **100%** | **≈ 89%** | Restam itens de evolução (namespaces, build incremental, stdlib ampla, AST backend) |

---

## 1) O que já funciona (confirmado por testes)

### Pipeline e CLI (`src/principal.c`)
- `make clean && make` compila sem warnings (`-Wall -Wextra`).
- Comandos: `-h/--help`, `-v/--version`, `version`, `check`, `build`, `run`, `-c`, `-r`.
- Opções de diagnóstico: `--verbose` (contexto de escopo/função), `--quiet` (suprime mensagens), `--color` (ANSI).
- Códigos de saída conforme especificação: `0` sucesso, `1` erro semântico/sintático/tradução, `64` uso inválido, `66` fonte inacessível. Erros semânticos agora retornam `1` (antes retornavam `66`).
- `codigo_gerado.c` é removido quando há erro de tradução.

### Léxico (`src/lexico.c`)
- Palavras-chave, identificadores, inteiros/reais, cadeias, operadores e pontuação; comentários `#`, `//`, `/* */`.
- Contagem precisa de linha **e coluna** com normalização de `\r\n`, inclusive após lookahead e comentários.

### Semântica (`include/semantico.h`, `src/semantico.c`)
- **Escopos hierárquicos reais** (pilha de escopos com resolução local → ancestral), abertos/fechados em `bloco()` e em parâmetros de funções.
- **Sistema de tipos completo** (`TipoInfo`): tipo base, nível de ponteiro, dimensões de vetor, constância e nome de registro.
- **Inferência de tipos em expressões** com precedência/associatividade e redução pilha-based (`src/tradutor_expressao.c`), escolhendo `printf("%d"/"%g"/"%s")` pelo tipo real da expressão (`src/tradutor_string.c`).
- Validação de:
  - identificadores não declarados (`SEM003`) e redeclaração no mesmo escopo (`SEM002`);
  - funções duplicadas (`SEM006`), existência (`SEM007`), aridade (`SEM008`), tipos de argumentos (`SEM009`) e tipo de retorno (`SEM010`);
  - operadores incompatíveis (`SEM011`), atribuições/inicializações incompatíveis (`SEM012`), tipos ausentes (`SEM013`), índices não numéricos (`SEM015`);
  - campos de registro e acessos `.` / `->` (`SEM005`);
  - imutabilidade de `constante` (`SEM016`);
  - nativas de hardware (`ligar`, `desligar`, `esperar`) exigindo `inteiro` exato (ex.: `tests/6.lp`).
- Diagnósticos acumulativos, categorizados com código, arquivo:linha:coluna, trecho da linha, caret apontando para o símbolo e deduplicação de mensagens idênticas.

### Tradutores (`src/tradutor_*.c`, `src/gerador.c`, `src/formatador_c.c`)
- Declarações de variáveis/constantes, registros (`struct`), vetores/matrizes, ponteiros (`&`, `*`, `->`, `(*u).id`).
- `exibir` com formatação dinâmica por tipo; captura aninhada de código C no gerador para inferir tipos sem duplicar emissão.
- Controle de fluxo: `se/senao`, `enquanto`, `sempre`, `para` (limites e estilo C), `escolha/caso/padrao`, `retorne/retorno`.
- Funções com assinatura registrada antes do corpo (suporta recursividade), parâmetros por valor/registro/ponteiro.
- Concatenação de cadeias segura `lp_juntar` (macro `juntar` aloca novo buffer e atualiza o ponteiro, eliminando UB de `strcat` sobre literals).

### Módulos (`src/modulos.c`, `src/sintatico.c`)
- `usar "arquivo.lp"` agora **carrega e traduz efetivamente** o módulo, resolvendo caminho relativo ao fonte.
- Módulos são traduzidos antes do fonte principal, para que funções/registros exportados fiquem visíveis.
- Cache por caminho (inclusão duplicada é idempotente), detecção de módulo ausente (`MOD002`) e de ciclo (`MOD001`).
- Exemplo verificado: `tests/24.lp` + `tests/utils.lp` → `exibir_alerta` definida no módulo é chamada corretamente.

### Biblioteca padrão (`src/biblioteca_padrao.c`, `include/biblioteca_padrao.h`)
- Entrada/saída e texto: `lp_exibir_alerta`, `ler_numero`, `ler_dados` (aloca o buffer lido), `tamanho_texto`, `iguais`, `juntar` (`lp_juntar`, sem sobrescrever literais).
- Matemática e conversões: `valor_absoluto`, `raiz`, `potencia`, `arredondar`, `inteiro_para_cadeia`, `real_para_cadeia`.
- Hardware: `ligar`, `desligar`, `esperar` (vinculação com `-lm` no Makefile e no runner).

### Testes (`tests/run_tests.sh`, `.github/workflows/ci.yml`)
- **88 arquivos `.lp`**: **77 positivos** (incluindo `tests/55.lp`, corrigido, e `tests/79.lp` para stdlib) e **11 negativos** (`5.lp`, `6.lp`, `38.lp` + 8 `neg_*.lp` novos).
- **57 positivos compilados e executados** com `timeout 5` (não apenas `check`); entradas em `tests/entradas/` e saídas golden em `tests/saidas/` são comparadas com `diff`.
- Verificação explícita de códigos de saída: `66` para fonte ausente e `1` para erro semântico.
- CI do GitHub Actions executa `make clean && make`, a suíte completa e checagens de diagnósticos (`SEM003`, `SEM009`).
- Novos negativos: `neg_constante`, `neg_tipo_atribuicao`, `neg_nao_declarada`, `neg_aridade`, `neg_retorno`, `neg_campo`, `neg_modulo_ausente`, `neg_funcao_duplicada`.

---

## 2) Correções e avanços desta fase (em relação ao status inicial)

1. Reescrita do motor semântico em `include/semantico.h` / `src/semantico.c`: `TipoInfo`, `FuncaoInfo`, escopos aninhados, tabela de símbolos com visibilidade hierárquica, registros/campos, registro de funções/nativas, inferência de operações e API de diagnósticos.
2. Reescrita de `src/tradutor_expressao.c`: avaliação por precedência reduzindo a pilha, propagação de tipos, validação de chamadas e argumentos, suporte a `e/ou/nao`, `ler()` em expressão, `*&var` e `*ptr.campo`.
3. Reescrita de `src/tradutor_variavel.c`, `src/tradutor_funcao.c`, `src/tradutor_registro.c`, `src/tradutor_string.c` e `src/gerador.c` (captura aninhada) para integrar o novo motor semântico.
4. Atualização de `src/sintatico.c`: `constante`, atribuições e operadores compostos com validação de tipo/constância, `retorne` validado, correção de `(*u).id`, escopos em `bloco()`, e integração real de módulos com pré-varredura de `usar`.
5. Correção dos códigos de saída e inclusão de `--verbose`, `--quiet`, `--color` em `src/principal.c`; correção de coluna no léxico e caret nos diagnósticos.
6. `juntar` passou a usar `lp_juntar` e `ler_dados` aloca o buffer lido; `tests/55.lp` promovido a positivo e `tests/6.lp` movido para negativo (conforme sua própria expectativa documentada).
7. Expansão da suíte para execução real de programas e 8 novos testes negativos; alinhamento de `.gitignore` e documentação.
8. Correção da emissão de `else` em `se/senao`, da limpeza da flag `constante` após declaração e do linker com `-lm` para funções matemáticas.
9. Entradas/saídas golden (`tests/entradas/`, `tests/saidas/`), correção da verificação de arquivo de entrada no runner e workflow de CI em `.github/workflows/ci.yml`.

---

## 3) O que falta para 100% (priorizado)

### A. Módulos e build (maior lacuna)
- [ ] Namespaces/exportação explícita (hoje os símbolos de módulos entram no mesmo escopo global).
- [ ] Compilação em unidades separadas e linking, em vez de concatenação em `codigo_gerado.c`.
- [ ] Manifesto de projeto, diretório de artefatos configurável e build incremental/cache.

### B. Linguagem e tipos
- [ ] Conversões explícitas de tipo (`inteiro(3.7)`, etc.).
- [ ] Regras formais de precedência/associatividade documentadas e tabeladas.
- [ ] Nulidade/ponteiro nulo e operadores de acesso seguro.
- [ ] Vetores dinâmicos e strings mutáveis com gestão de memória definida.
- [ ] Inicialização padrão garantida para variáveis locais/ponteiros.

### C. Biblioteca padrão
- [x] Funções básicas de matemática e conversão (`valor_absoluto`, `raiz`, `potencia`, `arredondar`, `inteiro_para_cadeia`, `real_para_cadeia`).
- [ ] Funções de arquivos, datas, coleções e sistema.
- [ ] Documentação formal da API estável da biblioteca padrão.

### D. Qualidade e infraestrutura
- [x] Simulação de entrada (stdin) e comparação de saída esperada (golden files) na suíte.
- [x] CI (GitHub Actions) executando `make` e `bash tests/run_tests.sh`.
- [ ] Separar parsing de geração em AST completa (`ast.c` hoje é inicializada, mas não é o backend principal).
- [ ] Depuração com fonte original / stack traces.
- [ ] Limpar artefatos versionados em `tests/gerados/` (o runner os regenera) e revisar scripts de instalação.

---

## 4) Como verificar

```bash
make clean && make
bash tests/run_tests.sh
./compilador_p --verbose check tests/5.lp     # erro SEM003 com linha, coluna e caret
./compilador_p --color check tests/6.lp       # erro SEM009 (pino deve ser inteiro)
./compilador_p run tests/55.lp                # ponteiros e registros
./compilador_p run tests/24.lp                # modulo 'usar "utils.lp"'
```

## 5) Histórico de medições

| Data | Positivos | Negativos | Executados | Falhas | Progresso |
|---|---:|---:|---:|---:|---:|
| 2026-03-11 (avaliação inicial) | 77 | 3 | 0 | 0 | ~62% |
| 2026-12-28 (após conclusão do núcleo) | 77 | 11 | 56 | 0 | ≈ 86% |
| 2026-12-28 (stdlib, golden files e CI) | 77 | 11 | 57 | 0 | **≈ 89%** |
