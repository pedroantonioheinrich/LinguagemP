# Folha de Dicas - Linguagem P v2.0

Referencia rapida para escrever, traduzir e executar programas em Linguagem P (versao de producao).

---

## Estrutura de um programa

Todo programa pode ter tipos, funcoes e um bloco `inicio` como ponto de partida.

```lp
inicio() {
    exibir("Hello, Linguagem P!");
}
```

```text
inicio() -> ponto de entrada
{ }      -> blocos de codigo
//       -> comentario de uma linha
/* */    -> comentario de varias linhas
;        -> opcional em muitas instrucoes
```

---

## Variaveis e tipos

| Tipo | Exemplo | Uso |
|---|---|---|
| `inteiro` | `10`, `-5` | Numeros inteiros |
| `real` | `3.14`, `-0.5` | Numeros decimais |
| `cadeia` | `"Texto"` | Strings |
| `logico` | `verdadeiro`, `falso` | Valores booleanos |

```lp
inteiro idade = 20;
real altura = 1.75;
cadeia nome = "Ana";
logico ativo = verdadeiro;

constante inteiro LED = 13; // imutavel: LED = 20 gera SEM016
```

---

## Comandos do compilador

```bash
make                       # compila ./compilador_p
./compilador_p check x.lp  # traduz e valida C
./compilador_p build x.lp  # gera 'programa'
./compilador_p run x.lp    # traduz, compila e executa
bash tests/run_tests.sh    # suíte completa
```

Opcoes: `--verbose`, `--quiet`, `--color`. Saida: `0` ok, `1` erro de compilacao/semantica, `64` uso invalido, `66` fonte ausente.
Novos comandos: `--incremental` / `-i` (verificacao incremental rapida, ~0.2s para milhoes de linhas), `--blood` (rodar blood tests), `--refinar` (verificar refinamentos).

---

## Entrada e saida

```lp
exibir("Digite seu nome:");

cadeia nome;
ler(nome);

// Aliases aceitos pelo compilador
leia(nome);
entrada(nome);

inteiro idade;
idade = ler();
exibir(nome);
exibir(idade);
```

- `exibir(valor)` imprime texto ou valores.
- `ler(variavel)` le dados para uma variavel existente.
- `ler()` pode ser usado dentro de uma atribuicao.
- `leia` e `entrada` sao aliases de entrada.

---

## Operadores

| Categoria | Operadores |
|---|---|
| Aritmeticos | `+`, `-`, `*`, `/`, `%` |
| Relacionais | `==`, `!=`, `<`, `>`, `<=`, `>=` |
| Logicos | `e`, `ou`, `nao` ou `&&`, `||`, `!` |
| Atalho | `+=`, `-=`, `*=`, `/=`, `%=` |
| Incremento | `++`, `--` |
| Atribuicao | `=` |

```lp
inteiro numero = 10;
numero += 5;
numero++;

logico pode_dirigir = idade >= 18 e numero > 0;
logico negado = nao pode_dirigir;
```

---

## Condicionais

```lp
se (idade >= 18) {
    exibir("Maior de idade");
} senao {
    exibir("Menor de idade");
}

se (nota >= 7 e frequencia >= 75) {
    exibir("Aprovado");
}
```

O `senao` pode ser encadeado diretamente com outro `se`.

```lp
se (nota >= 9) {
    exibir("Excelente");
} senao se (nota >= 7) {
    exibir("Aprovado");
} senao {
    exibir("Recuperacao");
}
```

---

## Lacos de repeticao

### Enquanto

```lp
enquanto (contador < 10) {
    exibir(contador);
    contador++;
}
```

### Sempre

```lp
sempre {
    // loop infinito
}
```

### Para com limites

```lp
para (i de 1 ate 10) {
    exibir(i);
}
```

### Para no estilo C

```lp
para (inteiro i = 0; i < 10; i++) {
    exibir(i);
}
```

A forma `i de inicio ate fim` percorre os limites de forma inclusiva.

---

## Vetores e matrizes

```lp
inteiro notas[3];
notas[0] = 8;
notas[1] = 9;
notas[2] = 10;

inteiro matriz[2][2];
matriz[0][0] = 1;
matriz[1][1] = 4;

exibir(notas[1]);
exibir(matriz[1][1]);
```

---

## Registros

```lp
registro Pessoa {
    cadeia nome;
    inteiro idade;
    real altura;
}

Pessoa aluno;
aluno.nome = "Pedro";
aluno.idade = 20;
aluno.altura = 1.80;

exibir(aluno.nome);
exibir(aluno.idade);
```

Exemplo com registro em vetor:

```lp
Pessoa pessoas[10];
pessoas[0].nome = "Ana";
exibir(pessoas[0].nome);
```

---

## Funcoes

```lp
funcao inteiro somar(inteiro a, inteiro b) {
    retorne a + b;
}

funcao vazio mensagem() {
    exibir("Executada!");
}

inicio() {
    inteiro resultado = somar(10, 5);
    exibir(resultado);
    mensagem();
}
```

- Use `retorne` ou `retorno` para devolver valores.
- Use `vazio` ou `void` para funcoes sem retorno.
- Parametros podem ser primitivos, registros ou ponteiros.

---

## Ponteiros

```lp
inteiro valor = 100;
inteiro* ptr = &valor;

exibir(*ptr);
*ptr = 200;
exibir(valor);
```

Passagem por referencia:

```lp
funcao vazio dobrar(inteiro* numero) {
    *numero = *numero * 2;
}

inicio() {
    inteiro valor = 10;
    dobrar(&valor);
    exibir(valor);
}
```

---

## Comandos especiais

| Comando | Descricao |
|---|---|
| `ligar(pino)` | Liga um pino |
| `desligar(pino)` | Desliga um pino |
| `esperar(ms)` | Aguarda em milissegundos |
| `juntar(destino, origem)` | Concatena strings (aloca novo buffer) |
| `iguais(s1, s2)` | Compara strings |
| `tamanho_texto(cadeia)` | Retorna o tamanho da cadeia |
| `valor_absoluto(n)` | Valor absoluto de `inteiro` |
| `raiz(x)` / `potencia(base, exp)` | Raiz e potencia de `real`/`inteiro` |
| `arredondar(x)` | Arredonda `real` para `inteiro` |
| `inteiro_para_cadeia(n)` / `real_para_cadeia(x)` | Converte para `cadeia` |

```lp
ligar(13);
esperar(500);
desligar(13);
exibir(inteiro_para_cadeia(valor_absoluto(-15)));
```

`ligar`, `desligar` e `esperar` exigem `inteiro`.

## Comandos novos (v2.0)

| Comando | Descricao |
|---|---|
| `efeitos <io, fs>` | Declara efeitos que a funcao utiliza (io, fs, rede, relogio, hardware, aleatorio) |
| `prover <servico> = <valor>` | Injetao automatica de implementacao para blood tests (ex: `prover fs = "conteudo"`; `prover aleatorio = 42`) |
| `afirmar <condicao> <expressao> <linha>` | Blood test inline: imprime [OK]/[FALHOU] e reporta no final |
| `blood test <nome>` | Bloco de testes que no final reporta Passou/Falhando; falhas causam _exit(1) |
| `verificar_refinamento <expr> <min> <max> <nome>` | Verifica refinamento em tempo de execucao (chamada interna) |

---

## Modulos

```lp
usar "utils.lp"

inicio() {
    exibir_alerta("Sistema iniciado");
}
```

O arquivo externo mencionado por `usar` e carregado e traduzido antes do programa principal (caminho relativo ao fonte). Funcoes e registros nele declarados ficam disponiveis; inclusoes duplicadas sao idempotentes e ciclos/modulos ausentes geram erro.

---

## Escolha

```lp
escolha (opcao) {
    caso 1:
        exibir("Primeira opcao");
    caso 2:
        exibir("Segunda opcao");
    padrao:
        exibir("Opcao invalida");
}
```

No codigo C gerado, cada ramo pode ser finalizado com `break` automaticamente pelo tradutor.

---

## Exemplo completo

```lp
registro Produto {
    cadeia nome;
    real preco;
}

funcao real calcular_total(real preco, inteiro quantidade) {
    retorne preco * quantidade;
}

inicio() {
    Produto item;
    item.nome = "Teclado";
    item.preco = 150.50;

    inteiro quantidade = 2;
    real total = calcular_total(item.preco, quantidade);

    exibir(item.nome);
    exibir("Total:");
    exibir(total);
}
```
