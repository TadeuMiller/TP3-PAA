#ifndef CIFRA_H
#define CIFRA_H

#include <stddef.h>

/* Aplica ou desfaz C = (B + chave) mod 256 sobre n bytes. */
void cifra_aplicar(const unsigned char *entrada, unsigned char *saida,
                   size_t n, int chave, int decifrar);

#endif
