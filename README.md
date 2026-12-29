# 📘 Linguagem P - Manual do Compilador e Especificação

> **Criador e Desenvolvedor:** Pedro Antônio Heinrich  
> **Instagram:** [@streetegist](https://instagram.com/streetegist)

---

A **Linguagem P** é uma linguagem de programação procedural, estaticamente tipada, desenvolvida para fins educacionais e automação simples. Ela combina a clareza da sintaxe em português com a eficiência da compilação para código nativo C, permitindo rodar programas em diversas arquiteturas com alta performance.

Este repositório contém o compilador completo, capaz de realizar análise léxica, sintática, semântica e geração de código otimizado.

---

## 🌍 Instalação Global (Recomendado)

Para instalar a Linguagem P em qualquer lugar do mundo e configurar o comando `lp` automaticamente, utilize o instalador via terminal:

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
lp build seu_arquivo.lp     # gera o executavel 'programa'
lp run seu_arquivo.lp       # traduz, compila e executa
```

Opções de diagnóstico (podem ser combinadas com qualquer comando):

```bash
lp --verbose check seu_arquivo.lp   # mostra contexto de escopo/funcao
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

* **Tipagem Forte:** `inteiro`, `real`, `cadeia`, `logico` e `vazio`, com inferência em expressões e validação de atribuições, argumentos e retornos.
* **Constantes imutáveis:** `constante inteiro LED = 13;` (reatribuição gera erro semântico `SEM016`).
* **Escopos hierárquicos:** blocos com sombreamento e resolução local → externa.
* **Vetores e matrizes:** índices `[]` com validação de tipo do índice.
* **Operadores Lógicos:** expressões complexas com `e`, `ou` e `nao` (ou `&&`, `||`, `!`).
* **Estruturas (Registros):** tipos customizados, campos validados e ponteiros para registros.
* **Ponteiros:** `&`, `*`, `->` e `(*u).campo` com validação de níveis e compatibilidade.
* **Modularização:** funções com parâmetros, retorno e recursividade, além de `usar "modulo.lp"` com carregamento real, cache e detecção de ciclos.
* **Hardware:** comandos nativos para automação: `ligar(pino)`, `desligar(pino)` e `esperar(ms)` (pino/tempo exigem `inteiro`).

Consulte `STATUS_DO_PROJETO.md` para o progresso detalhado (~89%) e o plano do que resta.

---

## 📂 Arquitetura do Compilador

O pipeline de tradução é dividido em módulos especializados:

1. **Análise Léxica (`lexico.c`):** Geração de tokens com linha/coluna.
2. **Análise Sintática (`sintatico.c`):** Orquestração da gramática, escopos e módulos.
3. **Análise Semântica (`semantico.c`):** Escopos hierárquicos, tipos, funções, registros e diagnósticos categorizados.
4. **Tradutores (`tradutor_*.c`):** Conversão de expressões, variáveis, funções, registros, fluxo e E/S para C.
5. **Gerador (`gerador.c`) e Biblioteca Padrão (`biblioteca_padrao.c`):** Emissão de `codigo_gerado.c` e runtime.

---

## 🛠 Desenvolvimento Manual

Para compilar o próprio compilador e rodar a suíte completa:

```bash
make clean && make
bash tests/run_tests.sh
```

O binário local é `./compilador_p` (equivalente ao `lp` instalado globalmente).

---

Este documento serve como a especificação oficial da versão 1.0 da Linguagem P.

Copyright (c) 2025 **Pedro Antônio Heinrich** ([@streetegist](https://www.google.com/url?sa=E&source=gmail&q=https://instagram.com/streetegist)).

```
