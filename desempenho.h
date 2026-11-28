#ifndef DESEMPENHO_H
#define DESEMPENHO_H

#include "busca.h"

typedef struct {
    double tempo_ms;
    size_t repeticoes;
} Medicao;

/* algoritmo: 0 = forca bruta; 1 = KMP. Nao inclui leitura ou alocacao. */
Medicao medir_tempo(int algoritmo, const unsigned char *texto, size_t n,
                   const unsigned char *padrao, size_t m,
                   size_t *posicoes, size_t *lps);
int executar_desempenho(const char *nome_csv);

#endif
