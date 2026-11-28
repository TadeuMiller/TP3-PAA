#include "busca.h"

size_t forca_bruta(const unsigned char *texto, size_t n,
                  const unsigned char *padrao, size_t m, size_t *posicoes)
{
    size_t i, j, quantidade = 0;

    if (m == 0 || m > n)
        return 0;

    for (i = 0; i <= n - m; i++) {
        j = 0;
        while (j < m && texto[i + j] == padrao[j])
            j++;

        if (j == m)
            posicoes[quantidade++] = i;
    }
    return quantidade;
}

size_t forca_bruta_contada(const unsigned char *texto, size_t n,
                          const unsigned char *padrao, size_t m,
                          size_t *posicoes, Comparacoes *comparacoes)
{
    size_t i, j, quantidade = 0;
    comparacoes->busca = 0;
    comparacoes->preprocessamento = 0;

    if (m == 0 || m > n)
        return 0;

    for (i = 0; i <= n - m; i++) {
        j = 0;
        while (j < m) {
            /* Conta somente a comparacao entre dois caracteres. */
            comparacoes->busca++;
            if (texto[i + j] != padrao[j])
                break;
            j++;
        }

        if (j == m)
            posicoes[quantidade++] = i;
    }
    return quantidade;
}
