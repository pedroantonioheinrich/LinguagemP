#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Biblioteca padrao da Linguagem P
#include "biblioteca_padrao.h"
#include "lp_gc.h"
#include "servicos.h"

int main() {
    int a;
    a = 10;
    printf("%d", a);
    a =  - 5;
    printf("%d", a);
    a = 10 +  - 3;
    printf("%d", a);
    a =  - 10 -  - 5;
    printf("%d", a);
    a = 5 *  - 2;
    printf("%d", a);
    a =  - 20 / 4;
    printf("%d", a);
    a = 10 % 3;
    printf("%d", a);
    a = 10 % 2;
    printf("%d", a);
    a =  - 10 % 3;
    printf("%d", a);
    int b;
    b = (2 + 3) *  - 4;
    printf("%d", b);
    int i;
    i = 0;
    i++;
    printf("%d", i);
    i++;
    printf("%d", i);
    i--;
    printf("%d", i);
    i--;
    printf("%d", i);
    int j;
    j =  - 5;
    j++;
    printf("%d", j);
    j--;
    printf("%d", j);
    int c;
    c = 0;
    while (c < 3) {
        c++;
        
    }
    printf("%d", c);
    int x;
    x = 10;
    x += 5;
    printf("%d", x);
    x -= 3;
    printf("%d", x);
    x *= 2;
    printf("%d", x);
    x /= 4;
    printf("%d", x);
    x %= 4;
    printf("%d", x);
    double f;
    f = 10.5;
    f += 4.5;
    printf("%g", f);
    f *= 2.0;
    printf("%g", f);
    f -= 10.0;
    printf("%g", f);
    f /= 2.0;
    printf("%g", f);
    int res;
    res = (10 > 5) && (2 < 4);
    printf("%d", res);
    res = (!((10 == 10)));
    printf("%d", res);
    int n;
    n = 10;
    if (n % 2 == 0) {
        printf("%d", 100);
        
    }
    n = 7;
    switch (n % 2) {
case 0:
printf("%d", 0);
    case 1:
printf("%d", 1);
    }
int calc;
    calc = (10 + 5) - (2 * 3);
    int k;
    k = 10;
    k += (5 * 2);
    printf("%d", k);
    int z;
    z -= (10 % 3);
    printf("%d", z);
    int m;
    m = 100;
    m++;
    m++;
    m--;
    printf("%d", m);
    int p;
    p = 50;
    printf("%d",  - p);
    printf("%d", 0 % 5);
    int total;
    total = 0;
    total += 10;
    total *= 2;
    total--;
    printf("%d", total);
    
}
