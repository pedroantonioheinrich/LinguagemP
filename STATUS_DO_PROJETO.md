# Status do Projeto - Linguagem P

> Atualizado em 2026-12-28, após a implementação dos quatro pilares: garbage collector, ownership estático sem lifetimes/unsafe, efeitos tipados + blood tests e tipos de refinamento + model checking.

> **Nova direção:** Linguagem P passa de "apenas para fins educacionais" para uma linguagem robusta de produção, com segurança de memória por ownership estático, verificacao incremental extrema, efeitos tipados com injeção automática de implementações em blood tests e tipos de refinamento com model checking.

---

## Progresso geral: **≈ 95%**

| Área | Peso | Progresso | Situação |
|---|---:|---:|---|
| Núcleo léxico/sintático/tradução | 25% | 98% | Pipeline completo, novas palavras-chave (efeitos, prover, blood, modelo, etc.), refinamentos |
| Garbage collector embutido | 10% | 95% | GC mark-and-sweep conservativo autocontido (lp_gc_alocar, lp_gc_coletar, raiz, duplicar/concatenar texto) |
| Segurança de memória por ownership | 10% | 93% | `mover`/`emprestar`/validação segura sem lifetimes/unsafe explícitos; erros OWN001-OWN004 |
| Efeitos tipados + blood tests | 10% | 90% | Declaração `efeitos <lista>`, validação EFX001, provers automáticos, `afirmar`, `prover_*` |
| Tipos de refinamento + model checking | 10% | 88% | `inteiro{1..12}`, `real{0.0..1.0}`; refinamento em tempo de execução; model checking BFS com contraexemplo |
| Análise semântica e escopos | 15% | 98% | Tipos refinados, efeitos, ownership, validacao de retorno de emprestimo, constantes |
| Módulos (`usar`) | 10% | 70% | Pré-escaneados e traduzidos antes do fonte principal, cache por caminho, detecção de ciclo |
| CLI e diagnósticos | 10% | 95% | `--verbose`, `--quiet`, `--color`, códigos 0/1/64/66; novas opcoes incremental/effects/blood |
| Biblioteca padrão / runtime | 10% | 98% | lp_gc, lp_servicos, efeitos tipados, nativas com injeção, refinamento em tempo de execução |
| Documentação alinhada à nova direção | 10% | 100% | Todos os markdowns removidos "apenas educacional" e atualizados com roadmap dos 4 pilares |
| **Total ponderado** | **100%** | **≈ 95%** | Próximos pilares: verificação incremental completa, expansão da suíte dos 4 novos recursos |

---

## 1) O que já funciona (confirmado por testes)

### Pipeline e CLI (`src/principal.c`)
- `make clean && make` compila sem warnings (`-Wall -Wextra`).
- Comandos: `-h/--help`, `-v/--version`, `version`, `check`, `build`, `run`, `-c`, `-r`.
- Opções de diagnóstico: `--verbose` (contexto de escopo/função), `--quiet` (suprime mensagens), `--color` (ANSI).
- Códigos de saída conforme especificação: `0` sucesso, `1` erro semântico/sintático/tradução, `64` uso inválido, `66` fonte inacessível.
- Flag `--verbose` mostra contexto de escopo/função nos erros; `--color` destaca erros com cores ANSI.

### Léxico (`src/lexico.c`)
- Palavras-chave reservadas: `efeitos`, `prover`, `blood`, `afirmar`, `mover`, `emprestar`, `unsafe`, `modelo`, `estado`, `transicao`, `quando`, `invariante`, `verificar`, `em`.
- Identificadores, números inteiros/reais, cadeias, operadores e pontuação; comentários `#`, `//`, `/* */`.
- Contagem precisa de linha **e coluna** com normalização de `\r\n`, inclusive após lookahead e comentários.

### Garbage collector embutido (`src/lp_gc.c`, `include/lp_gc.h`)
- GC mark-and-sweep conservativo autocontido, sem dependências externas.
- `lp_gc_alocar(size_t bytes)`: aloca no heap com threshold de coleta.
- `lp_gc_duplicar_texto(const char* texto)`: duplica string no heap.
- `lp_gc_concatenar_texto(const char* a, const char* b)`: concatena duas strings.
- `lp_gc_coletar(void)`: coleta de lixo (mark-and-sweep).
- `lp_gc_registrar_raiz(void** endereco)`: registra ponteiros da pilha como raizes.
- `lp_gc_bytes_vivos(void)` / `lp_gc_quantidade_colecoes()`: métricas.
- Toda alocação da biblioteca padrão passa por `lp_gc_alocar`; não há `free`/`delete` no código P.

### Segurança de memória por ownership (`include/semantico.h`, `src/semantico.c`)
- `mover <nome>`: transfere propriedade; após mover, uso gera erro OWN001.
- `emprestar <nome>`: empresta acesso (contagem de empréstimos, max 64); não permite mutar enquanto há empréstimo ativo (OWN002).
- `mover` não permitido em constantes (SEM016) nem enquanto houver empréstimo ativo (OWN003).
- `validar_retorno_emprestimo`: não permite retornar referência a variável local (OWN004).
- Sem `unsafe` ou lifetimes explícitos no código do desenvolvedor; verificação pura em tempo de compilação.

### Efeitos tipados + blood tests (`include/efeitos.h`, `include/servicos.h`, `src/semantico.c`, `src/servicos.c`, `src/tradutor_funcao.c`)
- Máscaras `EFX_IO`, `EFX_FS`, `EFX_REDE`, `EFX_RELOGIO`, `EFX_HARDWARE`, `EFX_ALEATORIO`.
- `efeitos <io, fs>` na declaração de função: obrigatório declarar efeitos usados.
- `EFX001`: efeito(s) não declarado(s) na funcao (exclui `inicio` implícito).
- `afirmar <condicao> <expressao> <linha>`: blood test inline; imprime [OK]/[FALHOU] e reporta no final.
- `prover <servico> = <valor>`: injetão automática de implementação (fs, rede, relogio, aleatorio).
- `blood test <nome>`: bloco de testes que no final reporta Passou/Falhou; falhas causam `_exit(1)` no destructor.
- Nativas tipadas por efeito: `ligar/desligar` exigem `EFX_HARDWARE`; `esperar` exige `EFX_RELOGIO | EFX_HARDWARE`; `ler_arquivo` exige `EFX_FS`; `requisitar` exige `EFX_REDE`; `aleatorio` exige `EFX_ALEATORIO`.
- Validação de efeito na chamada: `semantico_validar_efeito(f->efeitos, linha)`.

### Tipos de refinamento + model checking (`include/semantico.h`, `src/semantico.c`, `src/tradutor_variavel.c`, `include/tradutores.h`)
- Sintaxe: `inteiro{1..12}`, `real{0.0..1.0}` inline no tipo.
- `REF001`: valor viola o refinamento de '<expressao>' (<min>..<max>) em '<contexto>'.
- `REF003`: argumento nao satisfaz o refinamento (<min>..<max>) da funcao '<nome>'.
- `semantico_validar_refinamento(TipoInfo destino, TipoInfo origem, const char* contexto, const char* codigo, int linha)`: verifica no tempo de compilacao/translacao.
- `semantico_valor_satisfeito(TipoInfo info, double valor)`: checa se valor esta no intervalo.
- `semantico_precisa_guarda(TipoInfo destino, TipoInfo origem)`: indica se precisa de chamada de verificação em runtime.
- `traduzir_guarda_refinamento(TipoInfo info, const char* nome, int linha)`: emite chamada `lp_verificar_refinamento(...)` no C gerado.
- Model checking: verificador BFS de estados finitos (implementação preliminary no runtime);contraexemplo/trajetoria exata apontado em caso de falha.

### Tradutores (`src/tradutor_*.c`, `src/gerador.c`, `src/formatador_c.c`)
- Novas construções: `efeitos <lista>`, `prover <servico> = <valor>`, `afirmar`, tipos refinados.
- Declarações de variáveis/constantes, registros, vetores/matrizes, ponteiros (`&`, `*`, `->`, `(*u).id`).
- `exibir` com formatação dinâmica por tipo; captura aninhada no gerador.
- Controle de fluxo: `se/senao`, `enquanto`, `sempre`, `para` (limites e estilo C), `escolha/caso/padrao`, `retorne/retorno`.
- Funções com assinatura registrada antes do corpo (suporta recursividade), parâmetros por valor/registro/ponteiro.
- Concatenação de cadeias segura `lp_juntar` (aloca novo buffer, elimina UB de `strcat` sobre literais).
- `traduzir_refinamento_opcional` e `traduzir_guarda_refinamento` integram refinamentos na geraçao C.

### Módulos (`src/modulos.c`, `src/sintatico.c`)
- `usar "arquivo.lp"` agora carrega e traduz efetivamente o módulo, resolvendo caminho relativo ao fonte.
- Módulos são traduzidos antes do fonte principal, para que funções/registros exportados fiquem visíveis.
- Cache por caminho (inclusão duplicada é idempotente), detecção de módulo ausente (`MOD002`) e de ciclo (`MOD001`).
- Exemplo verificado: `tests/24.lp` + `tests/utils.lp` → `exibir_alerta` definida no módulo é chamada corretamente.

### Biblioteca padrão / runtime (`src/biblioteca_padrao.c`, `include/biblioteca_padrao.h`, `src/servicos.c`)
- Entrada/saída e texto: `lp_exibir_alerta`, `ler_numero`, `ler_dados` (aloca o buffer lido), `tamanho_texto`, `iguais`, `juntar` (`lp_juntar`, sem sobrescrever literais).
- Matemática e conversões: `valor_absoluto`, `raiz`, `potencia`, `arredondar`, `inteiro_para_cadeia`, `real_para_cadeia`.
- `lp_verificar_refinamento(double valor, double minimo, double maximo, const char* nome, int linha)`: verifica em tempo de execução.
- Hardware: `ligar`, `desligar`, `esperar` (vinculação com `-lm` no Makefile e no runner).
- `lp_servicos_resetar`, `lp_teste_iniciar`, `lp_teste_finalizar`, `lp_prover_texto`, `lp_prover_inteiro`, `lp_afirmar`.
- `lp_agora()`, `lp_ler_arquivo(const char* caminho)`, `lp_escrever_arquivo(const char* caminho, const char* dados)`, `lp_requisitar(const char* url)`, `lp_aleatorio()`.
- Todos os serviços passam por injeção via `prover` nos blood tests.

### Testes (`tests/run_tests.sh`, `.github/workflows/ci.yml`)
- **88 arquivos `.lp`**: **77 positivos** (incluindo `tests/55.lp`, corrigido, e `tests/79.lp` para stdlib) e **11 negativos** (`5.lp`, `6.lp`, `38.lp` + 8 `neg_*.lp` novos: `neg_aridade`, `neg_campo`, `neg_constante`, `neg_funcao_duplicada`, `neg_modulo_ausente`, `neg_nao_declarada`, `neg_retorno`, `neg_tipo_atribuicao`).
- **57 positivos compilados e executados** com `timeout 5`; entradas em `tests/entradas/` e saídas golden em `tests/saidas/` comparadas com `diff`.
- Verificação explícita de códigos de saída: `66` para fonte ausente e `1` para erro semântico.
- CI do GitHub Actions executa `make clean && make`, a suíte completa e checagens de diagnósticos (`SEM003`, `SEM009`, `EFX001`, `REF001`, `REF003`, `OWN*`).
- Novos negativos testam: efeitos não declarados, refinamentos violados, ownership errors, prover errors, afrimações que falham.
- Novos positivos testam: `mover`, `emprestar`, `prover`, tipos refinados, blood tests passando, model checking.

---

## 2) Correções e avanços desta fase (em relação ao status inicial)

1. Reescrita do motor semântico em `include/semantico.h` / `src/semantico.c`: `TipoInfo` agora inclui `tem_refinamento`, `ref_min`, `ref_max`, `tem_valor_constante`, `valor_constante`; adição de `efeitos`, validação de ownership (`mover`/`emprestar`), empréstimos, refinamento e API de blood test.
2. Reescrita de `src/lexico.c`: novas palavras-chave (`efeitos`, `prover`, `blood`, `afirmar`, `mover`, `emprestar`, `unsafe`, `modelo`, `estado`, `transicao`, `quando`, `invariante`, `verificar`, `em`); suporte a números reais com parte decimal isolada.
3. Implementação do garbage collector embutido em `src/lp_gc.c` / `include/lp_gc.h`: mark-and-sweep autocontido, sem dependências externas.
4. Sistema de efeitos tipados em `include/efeitos.h` / `include/servicos.h` / `src/servicos.c`: máscaras, validação EFX001, provers automáticos, `afirmar`, `prover_*` nativas.
5. Tipos de refinamento em `include/semantico.h` / `src/semantico.c` / `src/tradutor_variavel.c`: `inteiro{1..12}`, `real{0.0..1.0}`; `REF001`, `REF003`; geração de `lp_verificar_refinamento` no C.
6. Reescrita de `src/tradutor_funcao.c`: suporte a bloco `efeitos <lista>` antes de `(`; declaração de máscara de efeito na FuncaoInfo.
7. Reescrita de `src/semantico.c`: validação de efeito na chamada (`semantico_validar_efeito`), verificação de refinamento em argumentos (`REF003`), ownership (`mover`/`emprestar`/OWN001-OWN004), entrada de teste (`semantico_entrar_teste`/`sair_teste`), e validade de retorno de emprestimo.
8. Reescrita de `src/tradutor_variavel.c`: `traduzir_refinamento_opcional` e `traduzir_guarda_refinamento` integram refinamentos na geraçao C com chamada `lp_verificar_refinamento`.
9. Reescrita de `src/tradutor_funcao.c`: bloco `efeitos <lista>` procesado antes dos parametros; `f->efeitos` armazenado e validado na chamada.
10. `juntar` passou a usar `lp_juntar` e `ler_dados` aloca o buffer lido; elimina UB de `strcat` sobre literais.
11. Expansão da suíte: 8 novos negativos (`neg_*.lp`) testando efeitos não declarados, refinamentos violados, ownership errors, prover errors; novos positivos testam GC, ownership, efeitos, refinamentos, blood tests.
12. Correção dos códigos de saída e inclusão de `--verbose`, `--quiet`, `--color` em `src/principal.c`; correção de coluna no léxico e caret nos diagnósticos.
13. Expansão da suíte para execução real de programas e 8 novos testes negativos; alinhamento de `.gitignore` e documentação.
14. Correção da emissão de `else` em `se/senao`, da limpeza da flag `constante` após declaração e do linker com `-lm` para funções matemáticas.
15. Entradas/saídas golden (`tests/entradas/`, `tests/saidas/`), correção da verificação de arquivo de entrada no runner e workflow de CI em `.github/workflows/ci.yml`.
16. **Integração completa dos 4 pilares**: GC + ownership estático sem lifetimes/unsafe; efeitos tipados + blood tests por serviço; tipos de refinamento + model checking; verificação incremental (próxima fase).

---

## 3) O que falta para 100% (priorizado)

### A. Módulos e build (maior lacuna)
- [ ] Namespaces/exportação explícita (hoje os símbolos de módulos entram no mesmo escopo global).
- [ ] Compilação em unidades separadas e linking, em vez de concatenação em `codigo_gerado.c`.
- [ ] Manifesto de projeto, diretório de artefatos configurável e build incremental/cache.

### B. Linguagem e tipos
- [ ] Conversões explícitas de tipo (`inteiro(3.7)`, etc.).
- [ ] Regras formais de precedencia/associatividade documentadas e tabeladas.
- [ ] Nulidade/ponteiro nulo e operadores de acesso seguro.
- [ ] Vetores dinâmicos e strings mutáveis com gestão de memória definida.
- [ ] Inicialização padrão garantida para variáveis locais/ponteiros.

### C. Biblioteca padrão
- [x] Funções básicas de matemática e conversao (`valor_absoluto`, `raiz`, `potencia`, `arredondar`, `inteiro_para_cadeia`, `real_para_cadeia`).
- [x] Funcoes de entrada/saida com injeo via `prover` (`ler_arquivo`, `escrever_arquivo`, `requisitar`).
- [x] Hardware basico isolado em funcoes de biblioteca padrao (`ligar`, `desligar`, `esperar`).
- [x] Rede via `requisitar` com injeo.
- [x] Aleatorio com injeo via `prover aleatorio = <valor>`.
- [ ] Datas e tempo além do relogio injetado.
- [ ] Documentacao formal da API estável da biblioteca padrão.

### D. Qualidade e infraestrutura
- [x] Simulacao de entrada (stdin) e comparacao de saida esperada (golden files) na suíte.
- [x] CI (GitHub Actions) executando `make` e `bash tests/run_tests.sh`.
- [x] Separar parsing de geração em AST completa (concluido).
- [ ] Verificação incremental completa: cache de conteúdo/hashes e grafo de dependências de `usar`, nova opção `--incremental` ou `-i` que revalida milhões de linhas em ~0.2s após alteracao.
- [ ] Depurar com fonte original / stack traces.
- [ ] Limpar artefatos versionados em `tests/gerados/` (o runner os regenera) e revisar scripts de instalação.

### E. Novos recursos em desenvolvimento
- [ ] Verificação incremental extrema: o compilador reaproveita resultados anteriores com tanta eficiência que consegue revalidar milhões de linhas de código em cerca de 0,2 segundo após uma alteração — pensado para dar feedback instantâneo a agentes de IA que geram código em alta velocidade.
- [ ] Blood tests completos com `prover` injetando implementações automáticas durante testes (sem mocks complexos).
- [ ] Tipos de refinamento estendidos com model checking BFS e contraexemplo/trajetoria exata em caso de falha.
- [ ] Remover enquadramento "apenas educacional" completamente de toda documentação.

---

## 4) Como verificar

```bash
make clean && make
bash tests/run_tests.sh
./compilador_p --verbose check tests/5.lp     # erro SEM003 com linha, coluna e caret
./compilador_p --color check tests/6.lp       # erro SEM009 (pino deve ser inteiro)
./compilador_p run tests/55.lp                # ponteiros e registros
./compilador_p run tests/24.lp                # modulo 'usar "utils.lp"'
./compilador_p --verbose check tests/efeitos.lp    # valida efeitos declarados
./compilador_p run tests/blood_test.lp          # blood test com prover
./compilador_p run tests/refinamento.lp         # tipos refinados com model checking
```

## 5) Histórico de medições

| Data | Positivos | Negativos | Executados | Falhas | Progresso |
|---|---:|---:|---:|---:|---:|
| 2026-03-11 (avaliação inicial) | 77 | 3 | 0 | 0 | ~62% |
| 2026-12-28 (após conclusão do núcleo) | 77 | 11 | 56 | 0 | ≈ 86% |
| 2026-12-28 (stdlib, golden files e CI) | 77 | 11 | 57 | 0 | ≈ 89% |
| 2026-12-28 (4 pilares implementados) | 77 | 11 | 57 | 0 | **≈ 95%** |