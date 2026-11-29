# Linguagem P - Guia Completo de Instrucoes

> Referencia visual para criar, traduzir e executar programas em Linguagem P.

---

## Indice

1. [Como o compilador funciona](#1-como-o-compilador-funciona)
2. [Instalacao e uso](#2-instalacao-e-uso)
3. [Estrutura de um programa](#3-estrutura-de-um-programa)
4. [Variaveis e tipos](#4-variaveis-e-tipos)
5. [Entrada e saida](#5-entrada-e-saida)
6. [Operadores](#6-operadores)
7. [Controle de fluxo](#7-controle-de-fluxo)
8. [Vetores e matrizes](#8-vetores-e-matrizes)
9. [Registros](#9-registros)
10. [Funcoes](#10-funcoes)
11. [Ponteiros](#11-ponteiros)
12. [Strings e funcoes nativas](#12-strings-e-funcoes-nativas)
13. [Hardware e automacao](#13-hardware-e-automacao)
14. [Modulos](#14-modulos)
15. [Erros comuns](#15-erros-comuns)

---

# 1. Como o compilador funciona

O arquivo `.lp` nao vira codigo C por substituicao simples. Ele passa por varios modulos que analisam texto, estrutura, tipos e geracao.

```mermaid
flowchart LR
    A[Arquivo .lp] --> B[Analise lexica]
    B --> C[Analise sintatica]
    C --> D[Analise semantica]
    D --> E[Tradutores]
    E --> F[codigo_gerado.c]
    F --> G[GCC]
    G --> H[Programa executavel]
```

## O que acontece em cada etapa

| Etapa | Responsavel | Resultado |
|---|---|---|
| Lexica | `lexico.c` | Divide o texto em tokens |
| Sintatica | `sintatico.c` | Verifica estruturas como `se`, `para` e `funcao` |
| Semantica | `semantico.c` | Conhece tipos, variaveis, registros e ponteiros |
| Traducao | `tradutor_*.c` | Converte a sintaxe P para C |
| Geracao | `gerador.c` | Grava `codigo_gerado.c` |
| Compilacao | GCC | Gera o binario final |

Exemplo de transformacao:

```lp
inteiro idade = 18;
se (idade >= 18) {
    exibir("Maior de idade");
}
```

```c
int idade = 18;
if (idade >= 18) {
    printf("Maior de idade");
}
```

---

# 2. Instalacao e uso

## Requisitos

- GCC instalado
- Linux, macOS ou Windows com ambiente GCC disponivel
- Terminal

## Compilar a partir do codigo fonte

```bash
make clean
make
```

Isso cria o executavel `compilador_p`.

## Executar comandos

```bash
lp -h
lp -c programa.lp
lp -r programa.lp
```

| Comando | Acao |
|---|---|
| `lp -h` | Exibe ajuda |
| `lp -c programa.lp` | Traduz para `codigo_gerado.c` |
| `lp -r programa.lp` | Traduz, compila e executa |

A forma local do projeto usa o executavel `./compilador_p`:

```bash
./compilador_p -c tests/1.lp
./compilador_p -r tests/1.lp
```

## Compilar manualmente o C gerado

```bash
lp -c programa.lp
gcc codigo_gerado.c -o programa
./programa
```

## Executar toda a bateria

```bash
make test_all
make test_regressoes
```

`test_all` percorre todos os arquivos `.lp`. `test_regressoes` separa programas positivos e negativos e exige que os negativos falhem na verificacao semantica.

O Makefile cria os arquivos C em `tests/gerados/` e agora tambem verifica se o codigo gerado compila.

---

# 3. Estrutura de um programa

Um programa simples contem um bloco `inicio`.

```lp
inicio() {
    exibir("O programa iniciou!");
}
```

A estrutura visual pode ser lida assim:

```text
inicio()
   |
   +-- abre o bloco com {
   |
   +-- executa as instrucoes
   |
   +-- fecha o bloco com }
```

Um programa completo pode combinar registros, funcoes e inicio:

```lp
registro Pessoa {
    cadeia nome;
    inteiro idade;
}

funcao vazio apresentar(Pessoa p) {
    exibir(p.nome);
    exibir(p.idade);
}

inicio() {
    Pessoa usuario;
    usuario.nome = "Ana";
    usuario.idade = 20;
    apresentar(usuario);
}
```

Pontos importantes:

- `inicio` representa o ponto inicial do programa.
- O codigo dentro de uma chave pertence ao bloco atual.
- Comentarios `//` ignoram o restante da linha.
- Comentarios `/* */` podem ocupar varias linhas.
- O ponto e virgula e opcional em varios contextos, mas torna o codigo mais claro.

---

# 4. Variaveis e tipos

## Tipos disponiveis

| Tipo P | Representacao C | Exemplo |
|---|---|---|
| `inteiro` | `int` | `inteiro idade = 20;` |
| `real` | `double` | `real preco = 12.50;` |
| `cadeia` | `char*` | `cadeia nome = "Ana";` |
| `logico` | `bool` | `logico ativo = verdadeiro;` |
| `vazio` | `void` | Funcoes sem retorno |

```lp
inteiro quantidade = 10;
real temperatura = 36.5;
cadeia mensagem = "Sistema ativo";
logico ligado = verdadeiro;
```

## Declaracao com e sem inicializacao

```lp
inteiro contador;
contador = 0;

real media = 8.5;

constante inteiro LED = 13;
```

## Conversao mental

```text
inteiro quantidade = 10;  -->  int quantidade = 10;
real preco = 12.50;       -->  double preco = 12.50;
cadeia nome = "Ana";      -->  char* nome = "Ana";
logico ativo = verdadeiro;-->  bool ativo = 1;
```

## Literais

```lp
inteiro numero = -10;
real decimal = 3.1415;
cadeia texto = "Texto com espacos";
logico verdadeiro_valor = verdadeiro;
logico falso_valor = falso;
```

---

# 5. Entrada e saida

## Exibir valores

```lp
exibir("Bem-vindo!");
exibir(10);
exibir(3.14);
exibir(verdadeiro);
```

O tipo da variavel influencia o formato usado pelo C gerado:

```text
inteiro  -> printf("%d", valor)
real     -> printf("%g", valor)
cadeia   -> printf("%s", valor)
logico   -> 0 ou 1
```

## Ler uma variavel existente

```lp
cadeia nome;
inteiro idade;
real altura;

exibir("Digite seu nome:");
ler(nome);

exibir("Digite sua idade:");
ler(idade);

exibir("Digite sua altura:");
ler(altura);
```

## Ler diretamente em uma atribuicao

```lp
inteiro idade = ler();
real altura = ler();
```

## Aliases de entrada

O compilador aceita os seguintes comandos:

```lp
ler(variavel);
leia(variavel);
entrada(variavel);
```

## Entrada em registro ou vetor

```lp
registro Pessoa {
    cadeia nome;
    inteiro idade;
}

Pessoa pessoa;
ler(pessoa.nome);
ler(pessoa.idade);
```

```lp
inteiro valores[3];
ler(valores[0]);
ler(valores[1]);
ler(valores[2]);
```

---

# 6. Operadores

## Operadores aritmeticos

| Operador | Significado | Exemplo |
|---|---|---|
| `+` | Soma | `a + b` |
| `-` | Subtracao | `a - b` |
| `*` | Multiplicacao | `a * b` |
| `/` | Divisao | `a / b` |
| `%` | Resto | `10 % 3` |

## Operadores relacionais

| Operador | Significado |
|---|---|
| `==` | Igual |
| `!=` | Diferente |
| `<` | Menor |
| `>` | Maior |
| `<=` | Menor ou igual |
| `>=` | Maior ou igual |

## Operadores logicos

| Linguagem P | Alternativa simbolica | C |
|---|---|---|
| `e` | `&&` | `&&` |
| `ou` | `||` | `||` |
| `nao` | `!` | `!` |

```lp
logico resultado = (idade >= 18 e ativo == verdadeiro);
logico permitido = nao bloqueado;
logico acesso = administrador ou nivel >= 5;
```

## Atribuicoes compostas

```lp
inteiro valor = 10;
valor += 5;
valor -= 3;
valor *= 2;
valor /= 4;
valor %= 3;

inteiro contador = 0;
contador++;
contador--;
```

---

# 7. Controle de fluxo

## Estrutura `se`

```lp
se (condicao) {
    // executado quando verdadeiro
}
```

```lp
se (idade >= 18) {
    exibir("Maior de idade");
} senao {
    exibir("Menor de idade");
}
```

Fluxo visual:

```text
        condicao?
       /         \
   verdadeiro  falso
      |          |
 bloco se      bloco senao
```

## `senao se`

```lp
se (nota >= 9) {
    exibir("Excelente");
} senao se (nota >= 7) {
    exibir("Aprovado");
} senao {
    exibir("Em recuperacao");
}
```

## `enquanto`

```lp
inteiro contador = 0;

enquanto (contador < 5) {
    exibir(contador);
    contador++;
}
```

Fluxo visual:

```text
inicio -> testa condicao -> verdadeiro -> executa bloco -> testa novamente
                         -> falso --------------------------> continua
```

## `para` com limites

```lp
para (i de 1 ate 10) {
    exibir(i);
}
```

O compilador gera uma variavel numerica que comeca em `1` e termina em `10`, inclusive.

## `para` no estilo C

```lp
para (inteiro i = 0; i < 10; i++) {
    exibir(i);
}
```

Estrutura:

```text
para (inicio; condicao; incremento)
       |         |          |
       |         |          +-- executado ao final de cada repeticao
       |         +-- decide continuar ou parar
       +-- executado uma vez
```

## `sempre`

```lp
sempre {
    ligar(13);
    esperar(500);
    desligar(13);
    esperar(500);
}
```

Use apenas quando o programa realmente precisar permanecer em execucao indefinidamente.

## `escolha` e `caso`

```lp
inteiro opcao;
escolha (opcao) {
    caso 1:
        exibir("Primeira opcao");
    caso 2:
        exibir("Segunda opcao");
    padrao:
        exibir("Opcao invalida");
}
```

---

# 8. Vetores e matrizes

## Vetor

```lp
inteiro notas[3];

notas[0] = 8;
notas[1] = 9;
notas[2] = 10;

exibir(notas[0]);
exibir(notas[1]);
exibir(notas[2]);
```

Visualizacao:

```text
indices:        0       1       2
              +-------+-------+-------+
notas:        |   8   |   9   |  10   |
              +-------+-------+-------+
```

## Matriz bidimensional

```lp
inteiro matriz[2][3];

matriz[0][0] = 10;
matriz[1][2] = 20;

exibir(matriz[1][2]);
```

Visualizacao:

```text
              coluna 0  coluna 1  coluna 2
linha 0          [ ]       [ ]       [ ]
linha 1          [ ]       [ ]       [ ]
```

## Percorrer uma matriz

```lp
inteiro matriz[2][2];

para (inteiro i = 0; i < 2; i++) {
    para (inteiro j = 0; j < 2; j++) {
        ler(matriz[i][j]);
    }
}
```

---

# 9. Registros

Registros agrupam dados relacionados em um novo tipo.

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
```

Visualizacao:

```text
Pessoa aluno
+---------------------+
| nome   -> "Pedro"   |
| idade  -> 20        |
| altura -> 1.80      |
+---------------------+
```

## Exibir campos

```lp
exibir(aluno.nome);
exibir(aluno.idade);
exibir(aluno.altura);
```

## Vetor de registros

```lp
registro Produto {
    cadeia nome;
    real preco;
}

Produto produtos[10];
produtos[0].nome = "Teclado";
produtos[0].preco = 150.50;

exibir(produtos[0].nome);
exibir(produtos[0].preco);
```

---

# 10. Funcoes

## Sintaxe

```text
funcao tipo_retorno nome(parametros) {
    corpo
    retorne valor;
}
```

## Funcao sem retorno

```lp
funcao vazio mensagem(cadeia texto) {
    exibir(texto);
}

inicio() {
    mensagem("Ola!");
}
```

## Funcao com retorno

```lp
funcao inteiro somar(inteiro a, inteiro b) {
    retorne a + b;
}

inicio() {
    inteiro resultado = somar(10, 5);
    exibir(resultado);
}
```

## Funcao com retorno real

```lp
funcao real calcular_media(real a, real b) {
    retorne (a + b) / 2;
}
```

## Recursividade

```lp
funcao inteiro fatorial(inteiro n) {
    se (n <= 1) {
        retorne 1;
    }
    retorne n * fatorial(n - 1);
}

inicio() {
    exibir(fatorial(5));
}
```

Fluxo do fatorial:

```text
fatorial(5)
  -> 5 * fatorial(4)
  -> 5 * 4 * fatorial(3)
  -> 5 * 4 * 3 * fatorial(2)
  -> 5 * 4 * 3 * 2 * fatorial(1)
  -> 120
```

---

# 11. Ponteiros

Ponteiros guardam enderecos de memoria e permitem alteracao por referencia.

```lp
inteiro valor = 100;
inteiro* ptr = &valor;

exibir(*ptr);
*ptr = 200;
exibir(valor);
```

Visualizacao:

```text
valor             endereco       ptr
+------+         +--------+     +--------+
| 100  |  <----  | 0x100  | <-- | 0x100  |
+------+         +--------+     +--------+
```

## Passagem por referencia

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

Sinais importantes:

| Sinal | Significado |
|---|---|
| `&valor` | Endereco da variavel |
| `*ptr` | Valor apontado pelo ponteiro |
| `inteiro*` | Ponteiro para inteiro |
| `inteiro**` | Ponteiro para ponteiro |

## Ponteiro para registro

```lp
funcao vazio atualizar(Usuario* usuario) {
    usuario->idade = 21;
}
```

---

# 12. Strings e funcoes nativas

## Comparar strings

```lp
cadeia senha = "1234";

se (iguais(senha, "1234")) {
    exibir("Acesso permitido");
}
```

## Concatenar strings

```lp
cadeia nome = "Ana";
cadeia sobrenome = " Silva";

juntar(nome, sobrenome);
exibir(nome);
```

A macro `juntar(destino, origem)` usa concatenacao do C por meio de `strcat`.

## Medir tamanho

```lp
cadeia texto = "Linguagem P";
inteiro tamanho = tamanho_texto(texto);
exibir(tamanho);
```

---

# 13. Hardware e automacao

## Piscar LED

```lp
inicio() {
    inteiro led = 13;

    sempre {
        ligar(led);
        esperar(500);
        desligar(led);
        esperar(500);
    }
}
```

## Comandos disponiveis

| Comando | Descricao | Unidade |
|---|---|---|
| `ligar(pino)` | Liga um pino | Numero do pino |
| `desligar(pino)` | Desliga um pino | Numero do pino |
| `esperar(ms)` | Pausa a execucao | Milissegundos |
| `exibir_alerta(texto)` | Exibe uma mensagem de alerta | Texto |

## Fluxo visual

```text
ligar(pino)
    -> aguarda esperar(ms)
    -> desligar(pino)
    -> aguarda esperar(ms)
    -> repete
```

---

# 14. Modulos

Use `usar` para indicar dependencia de modulo:

```lp
usar "utils.lp"

inicio() {
    exibir_alerta("Sistema iniciado");
}
```

Cada modulo deve ser nomeado como texto:

```text
usar "nome_do_modulo.lp"
```

O uso atual esta preparado para ignorar a diretiva no fluxo principal, permitindo que modulos externos sejam tratados pelo processo de inclusao ou pelo ambiente que fornece os simbolos.

---

# 15. Erros comuns

## Variavel nao declarada

Errado:

```lp
se (sensor == 1) {
    exibir("Ativo");
}
```

Correto:

```lp
inteiro sensor = 1;

se (sensor == 1) {
    exibir("Ativo");
}
```

## Ler variavel sem declarar

Errado:

```lp
ler(idade);
```

Correto:

```lp
inteiro idade;
ler(idade);
```

## Tipo incorreto

```lp
inteiro valor = 10;
real resultado = valor / 3;
```

Para preservar resultado decimal, declare os operandos como `real`.

```lp
real valor = 10.0;
real resultado = valor / 3.0;
```

## Ponteiro de registro

Errado:

```lp
Pessoa* pessoa;
(*pessoa).idade;
```

Use uma sintaxe coerente com o tipo do ponteiro:

```lp
pessoa->idade;
```

Ou a forma antiga:

```lp
(*pessoa).idade;
```

## Chave nao fechada

Todo bloco aberto precisa ser fechado:

```lp
inicio() {
    se (verdadeiro) {
        exibir("OK");
    }
}
```

Estrutura de sinais:

```text
{ -> abre bloco
} -> fecha bloco
( -> abre expressao
) -> fecha expressao
[ -> abre indice
] -> fecha indice
```

## Parenteses em expressao logica

Quando a expressao tiver varios operadores, use parenteses:

```lp
se ((idade >= 18 e ativo == verdadeiro) ou administrador == verdadeiro) {
    exibir("Acesso permitido");
}
```

---

## Exemplo final completo

```lp
registro Sensor {
    inteiro id;
    real temperatura;
}

funcao logico superaquecimento(real temperatura) {
    retorne temperatura >= 40.0;
}

inicio() {
    Sensor sala;
    sala.id = 1;

    exibir("Digite a temperatura:");
    ler(sala.temperatura);

    se (superaquecimento(sala.temperatura)) {
        exibir("Alerta: superaquecimento!");
        ligar(13);
    } senao {
        exibir("Temperatura normal");
        desligar(13);
    }
}
```

```text
Entrada -> Declaracao -> Condicao -> Acao -> Saida
  |            |             |          |       |
  v            v             v          v       v
 ler()       Sensor       superaquec. ligar  exibir
```

---

## Referencia curta

```text
inicio()       ponto de entrada
inteiro        numero inteiro
real           numero decimal
cadeia         texto
logico         verdadeiro ou falso
se / senao     condicao
enquanto       repeticao condicional
para           repeticao por limites
sempre         repeticao infinita
registro       tipo composto
funcao         bloco reutilizavel
retorne        retorno da funcao
&              endereco
*              desreferencia
exibir()       saida
ler()          entrada
```

