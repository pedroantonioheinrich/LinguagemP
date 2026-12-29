#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

typedef struct {
int id;
double altura;
int idade;
} Pessoa;

typedef struct {
int codigo;
double preco;
} Item;

void trocar(int* a, int* b) {
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
    
}

int soma(int x, int y) {
    return x + y;
    
}

double area_circulo(double raio) {
    return 3.14 * raio * raio;
    
}

void dobrar_reg(Pessoa* p) {
    (*p).idade = (*p).idade * 2;
    
}

int main() {
    int a;
    a = 10;
    int b;
    b = 20;
    printf("T1 - Soma Simples:");
    printf("%d", a + b);
    printf("T2 - Subtracao:");
    printf("%d", b - a);
    printf("T3 - Multiplicacao:");
    printf("%d", a * b);
    printf("T4 - Divisao:");
    printf("%d", b / a);
    printf("T5 - Expressao Complexa:");
    printf("%d", (a + b) * 2 / 3);
    double r1;
    r1 = 10.5;
    double r2;
    r2 = 2.0;
    printf("T6 - Real Soma:");
    printf("%g", r1 + r2);
    printf("T7 - Real Divisao:");
    printf("%g", r1 / r2);
    int neg;
    neg =  - 50;
    printf("T8 - Negativos:");
    printf("%d", neg + 100);
    printf("T9 - Modulo (simulado):");
    printf("%d", 10 - 3);
    printf("T10 - Atribuicao Multipla:");
    a = b;
    printf("%d", a);
    printf("T11 - Se Verdadeiro:");
    if (a == 20) {
        printf("%d", 1);
        
    }
    printf("T12 - Se Falso:");
    if (a < 10) {
        printf("%d", 0);
        
    }
    printf("T13 - Enquanto decremento:");
    int contador;
    contador = 3;
    while (contador > 0) {
        printf("%d", contador);
        contador = contador - 1;
        
    }
    printf("T14 - Se encadeado:");
    if (1 > 0) {
        if (2 > 1) {
            printf("%d", 200);
            
        }
        
    }
    int x;
    x = 100;
    int* ptr;
    ptr = &x;
    printf("T21 - Endereco/Referencia:");
    printf("%d", *ptr);
    *ptr = 150;
    printf("T22 - Alteracao via ponteiro:");
    printf("%d", x);
    int** pptr;
    pptr = &ptr;
    printf("T23 - Ponteiro Duplo:");
    printf("%d", **pptr);
    **pptr = 300;
    printf("T24 - Alteracao via ponteiro duplo:");
    printf("%d", x);
    int* p2;
    p2 = &b;
    printf("T25 - Soma de valores apontados:");
    printf("%d", *ptr + *p2);
    printf("T26 - Ponteiro e Constante:");
    printf("%d", *ptr + 50);
    printf("T27 - Multiplicacao com Ponteiro:");
    printf("%d", *ptr * 2);
    printf("T28 - Ponteiro para Ponteiro soma:");
    printf("%d", **pptr + 100);
    *&x = 500;
    printf("T29 - Desreferencia imediata *&:");
    printf("%d", x);
    int* p_nulo;
    printf("T30 - Ponteiro p2 original:");
    printf("%d", *p2);
    printf("T36 - Chamada Funcao Soma:");
    printf("%d", soma(5, 5));
    int n1;
    n1 = 1;
    int n2;
    n2 = 9;
    trocar(&n1, &n2);
    printf("T37 - Troca via ponteiro n1:");
    printf("%d", n1);
    printf("T38 - Troca via ponteiro n2:");
    printf("%d", n2);
    printf("T39 - Area Circulo (Real):");
    printf("%g", area_circulo(2.0));
    printf("T40 - Funcao com expressao:");
    printf("%d", soma(a * 2, b));
    Pessoa p_teste;
    p_teste.id = 1;
    p_teste.idade = 25;
    p_teste.altura = 1.75;
    printf("T51 - Registro Campo Int:");
    printf("%d", p_teste.id);
    printf("T52 - Registro Campo Real:");
    printf("%g", p_teste.altura);
    Pessoa* ptr_p;
    ptr_p = &p_teste;
    printf("T53 - Registro via Ponteiro:");
    printf("%d", (*ptr_p).idade);
    (*ptr_p).idade = 30;
    printf("T54 - Alterar campo via ponteiro:");
    printf("%d", p_teste.idade);
    dobrar_reg(&p_teste);
    printf("T55 - Funcao alterando registro:");
    printf("%d", p_teste.idade);
    Item it;
    it.codigo = 999;
    it.preco = 49.90;
    printf("T56 - Segundo Registro:");
    printf("%g", it.preco);
    int escopo;
    escopo = 10;
    {
        int escopo;
        escopo = 20;
        printf("T66 - Shadowing Interno:");
        printf("%d", escopo);
        
    }
    printf("T67 - Escopo Original:");
    printf("%d", escopo);
    int val;
    val = (10 + (20 * (30 / 10)));
    printf("T76 - Parenteses aninhados:");
    printf("%d", val);
    int* p_final;
    p_final = &val;
    printf("T77 - Ponteiro de expressao:");
    printf("%d", *p_final + 1);
    printf("T78 - Fim de bateria...");
    printf("T79 - Teste Real em Expressao:");
    printf("%g", 10.0 / 4.0);
    printf("T80 - Ultimo Teste:");
    printf("%d", 80);
    
}
