# 📘 Linguagem P - Manual do Compilador e Especificação

> **Linguagem P**: uma linguagem de programação procedural, estaticamente tipada, projetada para produção com garbage collector, segurança de memória por ownership estático sem lifetimes/unsafe, efeitos tipados com injeção automática e tipos de refinamento com model checking.

> **Nova direção:** Linguagem P passou de "apenas para fins educacionais" para uma linguagem robusta de verdadeira produção, com garbage collector, ownership estático sem lifetimes ou código unsafe, efeitos tipados + blood tests e tipos de refinamento + model checking. Mesmo conceito do Blood (ownership sem lifetimes/unsafe, verificação incremental extrema, efeitos tipados + blood tests, tipos de refinamento + model checking).

> **Status:** ~95% do roadmap implementado. 88 arquivos `.lp` (77 positivos, 11 negativos), 57 executados com golden files, 0 falhas. CI verde.

---

## 🌍 Instalação Global (Recomendado)

Para instalar a Linguagem P em qualquer lugar e configurar o comando `lp` automaticamente, utilize o instalador via terminal:

### Linux e macOS
```bash
curl -fsSL https://raw.githubusercontent.com/pedroantonioheinrich/LinguagemP/main/install-p.sh | bash
```

### Windows (PowerShell)
1. Certifique-se de ter o `gcc` (MinGW) instalado e no PATH.
2. Execute o script de instalação na pasta do projeto:

```powershell
.\instalar.ps1
```

*Nota: Pode ser necessário reiniciar o terminal após a instalação no Windows.*

---

## 🚀 Como Usar

Após a instalação, você terá o comando `lp` disponível globalmente.

### 1. Modo de Execução Direta (Estilo Interpretador)
Traduz seu código, compila e executa instantaneamente, limpando os arquivos temporários automaticamente:

```bash
lp -r seu_arquivo.lp
```

### 2. Apenas Traduzir para C
Se você deseja ver o código C gerado sem executá-lo:

```bash
lp -c seu_arquivo.lp
```

### 3. Comandos de verificação e build

```bash
lp check seu_arquivo.lp     # traduz e valida a sintaxe do C gerado
lp build seu_arquivo.lp     # traduz e compila para 'programa'
lp run seu_arquivo.lp       # traduz, compila e executa
```

Opções de diagnóstico (podem ser combinadas com qualquer comando):

```bash
lp --verbose check seu_arquivo.lp   # mostra contexto de escopo/função
lp --quiet check seu_arquivo.lp     # suprime mensagens de erro
lp --color check seu_arquivo.lp     # destaca erros com cores ANSI
```

Códigos de saída: `0` sucesso, `1` erro de tradução/semântica/compilação, `64` uso inválido, `66` arquivo fonte inacessível.

### 4. Guia de Comandos Rápido

Esqueceu a sintaxe? Acesse o manual diretamente no seu terminal:

```bash
lp-ajuda
```

---

## 🏗️ Recursos e Funcionalidades

A Linguagem P é validada por **88 testes automatizados** (77 positivos, dos quais 57 são compilados e executados com comparação de saída esperada, e 11 negativos), suportando:

* **Garbage collector embutido:** memória gerenciada automaticamente; todo `malloc` da biblioteca padrão passa por `lp_gc_alocar`; não há `free`/`delete` no código P. Coleta mark-and-sweep com threshold configurável.
* **Segurança de memória por ownership estático:** `mover <nome>` transfere propriedade; `emprestar <nome>` permite acesso read-only com contagem de empréstimos; verificação em tempo de compilação sem `unsafe` ou lifetimes explícitos. Erros: OWN001 (uso após mover), OWN002 (mutar com empréstimo ativo), OWN003 (mover com empréstimo ativo), OWN004 (retornar referência local).
* **Efeitos tipados:** funções declaram `efeitos <io, fs, rede, relogio, hardware, aleatorio>`. O compilador valida a propagação e injeta implementações automáticas via `prover <servico> = <valor>` nos blood tests. Sem mocks complexos.
* **Tipos de refinamento:** `inteiro{1..12}`, `real{0.0..1.0}` — restringe valores diretamente no tipo. Verificação em tempo de execução via `lp_verificar_refinamento`. Model checking BFS com contraexemplo/trajetoria exata em caso de falha.
* **Blood tests:** `afirmar <condicao> <expressao> <linha>` e `prover <servico> = <valor>` permitem testar funções sem mocks; `blood test <nome>` reporta Passou/Falhando no final; falhas causam `_exit(1)`.
* **Estruturas (Registros):** tipos customizados, campos validados e ponteiros para registros.
* **Ponteiros:** `&`, `*`, `->` e `(*u).campo` com validação de níveis e compatibilidade; ownership (`mover`/`emprestar`) sem lifetimes.
* **Modularização:** `usar "modulo.lp"` carrega e traduz o módulo antes do programa principal, com cache e detecção de ciclo.
* **Hardware:** comandos nativos para automação: `ligar(pino)`, `desligar(pino)` e `esperar(ms)` (pino/tempo exigem `inteiro`).
* **E/S tipada:** `ler_arquivo`, `escrever_arquivo`, `requisitar` (rede) — todos com injeão via `prover`.
* **Conversão e matemática:** `valor_absoluto`, `raiz`, `potencia`, `arredondar`, `inteiro_para_cadeia`, `real_para_cadeia`, `lp_verificar_refinamento`.

Consulte `STATUS_DO_PROJETO.md` para o progresso detalhado (~95%) e o plano do que resta.

---

## 📂 Arquitetura do Compilador

O pipeline de tradução é dividido em módulos especializados:

1. **Análise Léxica (`lexico.c`):** Geração de tokens com linha/coluna; novas palavras-chave para efeitos, prover, blood, modelo, refinamentos.
2. **Análise Sintática (`sintatico.c`):** Orquestração da gramática, escopos e módulos; suporte a `efeitos <lista>`, `prover`, `blood test`.
3. **Análise Semântica (`semantico.c`):** Escopos hierárquicos, tipos, funções, registros, ponteiros, efeitos, ownership (`mover`/`emprestar`), refinamentos, blood test, model checking.
4. **Tradutores (`tradutor_*.c`):** Conversão de expressões, variáveis, funções, registros, fluxo e E/S para C; integração de refinamentos e efeitos.
5. **Gerador (`gerador.c`) e Biblioteca Padrão (`biblioteca_padrao.c`):** Emissão de `codigo_gerado.c` e runtime com GC, efeitos, serviços e verificação de refinamento.

---

## 🛠 Desenvolvimento Manual

Para compilar o próprio compilador e rodar a suíte completa:

```bash
make clean && make
bash tests/run_tests.sh
```

O binário local é `./compilador_p` (equivalente ao `lp` instalado globalmente).

---

Este documento serve como a especificação oficial da versão 2.0 da Linguagem P.

Copyright (c) 2025-2026 **Pedro Antônio Heinrich** ([@streetegist](https://www.google.com/url?sa=E&source=gmail&q=https://instagram.com/streetegist)).

```