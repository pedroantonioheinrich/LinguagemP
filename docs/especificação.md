# Especificacao da Linguagem P

Esta especificacao descreve a sintaxe e o comportamento suportados pelo compilador atual.

## 1. Programa

Um arquivo-fonte usa extensao `.lp` e pode conter registros, funcoes e um bloco `inicio`.

```lp
inicio() {
    exibir("Ola");
}
```

O bloco `inicio` representa o ponto de entrada de execucao.

## 2. Comentarios

- `// texto` ignora o restante da linha.
- `# texto` ignora o restante da linha.
- `/* texto */` ignora texto em uma ou varias linhas.

## 3. Tipos

| Tipo | Representacao C | Literal |
|---|---|---|
| `inteiro` | `int` | `10`, `-5` |
| `real` | `double` | `3.14` |
| `cadeia` | `char*` | `"texto"` |
| `logico` | `bool` | `verdadeiro`, `falso` |
| `vazio` | `void` | Nao possui literal |

## 4. Declaracoes

```lp
inteiro idade = 20;
real altura;
cadeia nome;
logico ativo = verdadeiro;
constante inteiro PINO = 13;
```

Declaracoes podem ser locais ou globais conforme o contexto atual. Nomes sao sensiveis a maiusculas e minusculas.

## 5. Vetores e matrizes

```lp
inteiro notas[3];
inteiro matriz[2][2];
notas[0] = 10;
matriz[1][1] = 20;
```

Indices sao expressos em colchetes e seguem a numeracao iniciada em zero do C.

## 6. Operadores

### Aritmeticos

`+`, `-`, `*`, `/`, `%`, `++`, `--`.

### Relacionais

`==`, `!=`, `<`, `>`, `<=`, `>=`.

### Logicos

- `e` ou `&&`
- `ou` ou `||`
- `nao` ou `!`

### Compostos

`+=`, `-=`, `*=`, `/=`, `%=`.

A precedencia basica segue a precedencia de C. Parenteses devem ser usados para expressar associacao em grupos complexos.

## 7. Entrada e saida

```lp
exibir("Mensagem");
exibir(valor);
ler(valor);
leia(valor);
entrada(valor);
inteiro idade = ler();
```

`exibir` gera chamadas `printf`. `ler`, `leia` e `entrada` geram leitura tipada do usuario.

## 8. Condicionais

```lp
se (condicao) {
    // verdadeiro
} senao {
    // falso
}
```

`se` aceita expressoes e pode ser combinado com `senao se`.

## 9. Repeticao

```lp
enquanto (condicao) {
    // repetir
}

sempre {
    // repetir indefinidamente
}

para (i de 1 ate 10) {
    exibir(i);
}

para (inteiro i = 0; i < 10; i++) {
    exibir(i);
}
```

## 10. Escolha

```lp
escolha (valor) {
    caso 1:
        exibir("Um");
    caso 2:
        exibir("Dois");
    padrao:
        exibir("Outro");
}
```

## 11. Registros

```lp
registro Pessoa {
    cadeia nome;
    inteiro idade;
}

Pessoa pessoa;
pessoa.nome = "Ana";
pessoa.idade = 20;
exibir(pessoa.nome);
```

Campos sao acessados por `.`. Ponteiros para registros usam `->`.

## 12. Funcoes

```lp
funcao inteiro somar(inteiro a, inteiro b) {
    retorne a + b;
}

funcao vazio mensagem(cadeia texto) {
    exibir(texto);
}
```

`retorne` e `retorno` encerram uma funcao e podem devolver um valor. Funcoes `vazio` nao possuem valor de retorno.

## 13. Ponteiros

```lp
inteiro valor = 10;
inteiro* ponteiro = &valor;
*ponteiro = 20;
```

- `&nome` obtem o endereco.
- `*nome` desreferencia o ponteiro.
- `Tipo*` declara ponteiro.
- `Tipo**` declara ponteiro para ponteiro.

## 14. Funcoes nativas

| Nome | Uso |
|---|---|
| `exibir` | Saida formatada |
| `ler` | Entrada tipada |
| `ligar` | Liga um pino |
| `desligar` | Desliga um pino |
| `esperar` | Aguarda milissegundos |
| `juntar` | Concatena strings (aloca novo buffer e atualiza o destino) |
| `iguais` | Compara strings |
| `tamanho_texto` | Retorna o tamanho de uma cadeia |
| `valor_absoluto` | Valor absoluto de um `inteiro` |
| `raiz` | Raiz quadrada de um `real` |
| `potencia` | Potencia de um `real` elevado a um `inteiro` |
| `arredondar` | Arredonda um `real` para `inteiro` |
| `inteiro_para_cadeia` | Converte `inteiro` para `cadeia` |
| `real_para_cadeia` | Converte `real` para `cadeia` |

As nativas `ligar`, `desligar` e `esperar` exigem um `inteiro` exato; `juntar`, `iguais` e `tamanho_texto` validam os tipos dos argumentos.

## 15. Modulos

```lp
usar "utils.lp"
```

A diretiva `usar` informa ao compilador uma dependencia externa. O compilador resolve o caminho relativo ao arquivo fonte, carrega e traduz o modulo antes do programa principal (para que seus simbolos estejam visiveis), mantem cache por caminho e detecta modulos ausentes e ciclos. Namespaces, exportacao explicita e compilacao em unidades separadas estao em evolucao.

## 16. Escopo

Variaveis sao visiveis no bloco onde foram declaradas e podem ser sombreadas por blocos internos. Variaveis globais sao visiveis no programa, conforme a implementacao atual.

## 17. Semantica

O compilador valida e informa identificadores nao declarados, redeclaracoes, constantes imutaveis, tipos incompativeis em inicializacoes/atribuicoes/operadores/indices, campos inexistentes, aridade e tipos de argumentos, existencia e duplicidade de funcoes, tipo de retorno e erros de modulos. Erros semanticos acumulam-se, impedem a geracao de `codigo_gerado.c` e fazem o CLI retornar `1`.

## 18. Diagnostico

Erros indicam arquivo, linha, coluna, codigo categorizado (`SEMnnn`/`MODnnn`), trecho do fonte e marcador de posicao. Exemplo:

```text
Erro Semantico [SEM003] tests/5.lp:3:9: identificador 'sensor' nao declarado
     3 |     se (sensor == 1) {
       |         ^
```

Opcoes de diagnostico: `--verbose` (contexto de escopo/funcao), `--quiet` (suprime mensagens), `--color` (cores ANSI).

Os codigos de saida da CLI sao:

- `0`: sucesso.
- `1`: erro de traducao, semantica, geracao ou compilacao C.
- `64`: uso incorreto da CLI.
- `66`: arquivo fonte inexistente ou inacessivel.
