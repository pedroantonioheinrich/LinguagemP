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
    int sensor;
    scanf("%d", &sensor);
    if (sensor == 1) {
        printf("%d", 111);
        
    }
    else {
        printf("%d", 000);
        
    }
    return 0;
    
}
