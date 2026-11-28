#ifndef BUSCA_H
#define BUSCA_H

#include <stddef.h>

typedef struct {
    unsigned long long busca;
    unsigned long long preprocessamento;
} Comparacoes;

/* As posicoes comecam em zero. Reserve pelo menos n elementos em posicoes.
   Um padrao vazio, ou maior que o texto, produz zero ocorrencias.
   As versoes contadas executam separadamente das versoes cronometradas. */
size_t forca_bruta(const unsigned char *texto, size_t n,
                  const unsigned char *padrao, size_t m, size_t *posicoes);
size_t forca_bruta_contada(const unsigned char *texto, size_t n,
                          const unsigned char *padrao, size_t m,
                          size_t *posicoes, Comparacoes *comparacoes);

/* KMP de referencia para comparar com a forca bruta.
   lps deve ter m elementos. Sua construcao faz parte da busca cronometrada. */
size_t kmp(const unsigned char *texto, size_t n,
           const unsigned char *padrao, size_t m, size_t *posicoes, size_t *lps);
size_t kmp_contado(const unsigned char *texto, size_t n,
                   const unsigned char *padrao, size_t m, size_t *posicoes,
                   size_t *lps, Comparacoes *comparacoes);

#endif
