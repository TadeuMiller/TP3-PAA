#include "busca.h"

/* lps[i]: tamanho do maior prefixo proprio do padrao[0..i]
   que tambem e sufixo. A tabela evita voltar no texto. */
static void montar_lps(const unsigned char *padrao, size_t m, size_t *lps)
{
    size_t i = 1, prefixo = 0;
    lps[0] = 0;
    while (i < m) {
        if (padrao[i] == padrao[prefixo]) {
            lps[i++] = ++prefixo;
        } else if (prefixo > 0) {
            prefixo = lps[prefixo - 1];
        } else {
            lps[i++] = 0;
        }
    }
}

size_t kmp(const unsigned char *texto, size_t n,
           const unsigned char *padrao, size_t m, size_t *posicoes, size_t *lps)
{
    size_t i = 0, j = 0, quantidade = 0;
    if (m == 0 || m > n)
        return 0;

    montar_lps(padrao, m, lps);
    while (i < n) {
        if (texto[i] == padrao[j]) {
            i++;
            j++;
            if (j == m) {
                posicoes[quantidade++] = i - m;
                j = lps[j - 1]; /* Permite ocorrencias sobrepostas. */
            }
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    return quantidade;
}

size_t kmp_contado(const unsigned char *texto, size_t n,
                   const unsigned char *padrao, size_t m, size_t *posicoes,
                   size_t *lps, Comparacoes *comparacoes)
{
    size_t i = 1, j = 0, quantidade = 0;
    comparacoes->busca = 0;
    comparacoes->preprocessamento = 0;
    if (m == 0 || m > n)
        return 0;

    lps[0] = 0;
    while (i < m) {
        comparacoes->preprocessamento++;
        if (padrao[i] == padrao[j]) {
            lps[i++] = ++j;
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            lps[i++] = 0;
        }
    }

    i = 0;
    j = 0;
    while (i < n) {
        comparacoes->busca++;
        if (texto[i] == padrao[j]) {
            i++;
            j++;
            if (j == m) {
                posicoes[quantidade++] = i - m;
                j = lps[j - 1];
            }
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    return quantidade;
}
