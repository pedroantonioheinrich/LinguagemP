#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

void dobrar(int* n) {
    *n = *n * 2;
    
}

void trocar(int* a, int* b) {
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
    
}

typedef struct {
int id;
double preco;
} Item;

void atualizar_item(Item* it, int novo_id) {
    (*it).id = novo_id;
    
}

int main() {
    int x;
    int* ptr;
    x = 100;
    ptr = &x;
    printf("T1 - Valor original x (100):");
    printf("%d", x);
    *ptr = 200;
    printf("T2 - x alterado via ponteiro (200):");
    printf("%d", x);
    printf("T3 - Valor via desreferencia do ponteiro (200):");
    printf("%d", *ptr);
    int y;
    y = 300;
    ptr = &y;
    printf("T4 - Ponteiro apontando para y (300):");
    printf("%d", *ptr);
    int** pptr;
    pptr = &ptr;
    printf("T5 - Ponteiro duplo (300):");
    printf("%d", **pptr);
    int val;
    val = 50;
    dobrar(&val);
    printf("T6 - Dobrar 50 (100):");
    printf("%d", val);
    int n1;
    int n2;
    n1 = 1;
    n2 = 9;
    trocar(&n1, &n2);
    printf("T7 - Troca n1 (9):");
    printf("%d", n1);
    printf("T8 - Troca n2 (1):");
    printf("%d", n2);
    dobrar(&n1);
    printf("T9 - Dobrar n1 trocado (18):");
    printf("%d", n1);
    int zero;
    zero = 0;
    dobrar(&zero);
    printf("T10 - Dobrar zero (0):");
    printf("%d", zero);
    int a;
    int b;
    a = 10;
    b = 20;
    int res;
    res = *&a + *&b;
    printf("T11 - Soma com desreferencia imediata (30):");
    printf("%d", res);
    *&a = 50;
    printf("T12 - Atribuicao com endereco (50):");
    printf("%d", a);
    int* p1;
    p1 = &a;
    printf("T13 - Operacao (*p1 + 5 = 55):");
    printf("%d", *p1 + 5);
    printf("T14 - Multiplicacao vs Ponteiro (50 * 2 = 100):");
    printf("%d", *p1 * 2);
    printf("T15 - Divisao com ponteiro (50 / 2 = 25):");
    printf("%d", *p1 / 2);
    Item meu_item;
    meu_item.id = 1;
    Item* ptr_item;
    ptr_item = &meu_item;
    printf("T16 - Registro via ponteiro ID (1):");
    printf("%d", (*ptr_item).id);
    (*ptr_item).id = 99;
    printf("T17 - Alterar ID via ponteiro (99):");
    printf("%d", meu_item.id);
    atualizar_item(&meu_item, 500);
    printf("T18 - Registro via funcao (500):");
    printf("%d", meu_item.id);
    meu_item.preco = 1.99;
    printf("T19 - Real no registro (1.99):");
    printf("%g", meu_item.preco);
    (*ptr_item).preco = 2.50;
    printf("T20 - Alterar Real via ponteiro (2.50):");
    printf("%g", meu_item.preco);
    {
        int interna;
        interna = 77;
        ptr = &interna;
        printf("T21 - Ponteiro para escopo interno (77):");
        printf("%d", *ptr);
        
    }
    int x_local;
    x_local = 10;
    if (x_local == 10) {
        int x_local;
        x_local = 20;
        printf("T22 - Shadowing Interno (20):");
        printf("%d", x_local);
        
    }
    printf("T23 - Shadowing Externo (10):");
    printf("%d", x_local);
    printf("T26-T30: Validando integridade da pilha...");
    int rec;
    rec = 5;
    dobrar(&rec);
    dobrar(&rec);
    printf("T30 - Dobro do dobro (20):");
    printf("%d", rec);
    char* nome;
    nome = "Linguagem P";
    printf("T31 - Exibir String:");
    printf("%s", nome);
    char** p_str;
    p_str = &nome;
    printf("T32 - Ponteiro para String:");
    printf("%s", *p_str);
    int final;
    final = (10 + *&val) / 2;
    printf("T36 - Expressao mista (30):");
    printf("%d", final);
    int check;
    check = 1000;
    int* p_check;
    p_check = &check;
    *p_check;
    printf("T40 - Atribuicao composta via ponteiro (1500):");
    printf("%d", check);
    printf("FIM DA BATERIA DE 40 TESTES");
    
}
