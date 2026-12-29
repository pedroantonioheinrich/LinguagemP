#ifndef EFEITOS_H
#define EFEITOS_H

/* Efeitos externos tipados. Uma funcao declara os servicos que utiliza e
 * o compilador valida a propagacao na arvore de chamadas. */

#define EFX_IO        0x01u
#define EFX_FS        0x02u
#define EFX_REDE      0x04u
#define EFX_RELOGIO   0x08u
#define EFX_HARDWARE  0x10u
#define EFX_ALEATORIO 0x20u

unsigned efeitos_do_nome(const char* nome);
const char* efeitos_para_texto(unsigned mascara);

#endif
