#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include "desempenho.h"

#define AMOSTRAS 3
#define MINIMO_SEGUNDOS 0.025

static double medir_lote(int algoritmo, const unsigned char *texto, size_t n,
                        const unsigned char *padrao, size_t m,
                        size_t *posicoes, size_t *lps, size_t repeticoes)
{
    size_t i;
    clock_t inicio, fim;

    inicio = clock();
    if (algoritmo == 0) {
        for (i = 0; i < repeticoes; i++)
            forca_bruta(texto, n, padrao, m, posicoes);
    } else {
        for (i = 0; i < repeticoes; i++)
            kmp(texto, n, padrao, m, posicoes, lps);
    }
    fim = clock();

    if (inicio == (clock_t)-1 || fim == (clock_t)-1 || fim < inicio)
        return -1.0;
    return (double)(fim - inicio) / CLOCKS_PER_SEC;
}

Medicao medir_tempo(int algoritmo, const unsigned char *texto, size_t n,
                   const unsigned char *padrao, size_t m,
                   size_t *posicoes, size_t *lps)
{
    Medicao resultado = {-1.0, 0};
    size_t repeticoes = 1;
    int amostra;
    double segundos, soma = 0.0;

    /* Calibra o lote para evitar tempos zerados em relogios menos precisos.
       Estes lotes de aquecimento nao entram na media final. */
    do {
        segundos = medir_lote(algoritmo, texto, n, padrao, m,
                              posicoes, lps, repeticoes);
        if (segundos < 0.0)
            return resultado;
        if (segundos >= MINIMO_SEGUNDOS)
            break;
        repeticoes *= 2;
    } while (repeticoes <= 1048576);

    for (amostra = 0; amostra < AMOSTRAS; amostra++) {
        segundos = medir_lote(algoritmo, texto, n, padrao, m,
                              posicoes, lps, repeticoes);
        if (segundos < 0.0)
            return resultado;
        soma += segundos;
    }
    resultado.tempo_ms = soma * 1000.0 / (AMOSTRAS * repeticoes);
    resultado.repeticoes = AMOSTRAS * repeticoes;
    return resultado;
}

static unsigned char letra_aleatoria(uint32_t *estado)
{
    /* Gerador simples, com aritmetica de 32 bits e semente fixa.
       Os bits superiores evitam o ciclo curto dos bits inferiores. */
    *estado = *estado * UINT32_C(1664525) + UINT32_C(1013904223);
    return (unsigned char)('a' + ((*estado >> 16) % 26));
}

static void gerar_caso(int cenario, unsigned char *texto, size_t n,
                      unsigned char *padrao, size_t m)
{
    size_t i;
    uint32_t estado = UINT32_C(2026);

    if (cenario == 0) {
        for (i = 0; i < n; i++)
            texto[i] = letra_aleatoria(&estado);
        for (i = 0; i < m; i++)
            padrao[i] = letra_aleatoria(&estado);
        /* Garante pelo menos estas tres ocorrencias nos tamanhos usados. */
        memcpy(texto + n / 4, padrao, m);
        memcpy(texto + n / 2, padrao, m);
        memcpy(texto + n - m, padrao, m);
    } else {
        memset(texto, 'a', n);
        memset(padrao, 'a', m);
        if (cenario == 1) {
            texto[n - 1] = 'b';
            padrao[m - 1] = 'b';
        }
    }
}

static int conferir(const unsigned char *texto, size_t n,
                    const unsigned char *padrao, size_t m,
                    size_t *pos_fb, size_t *pos_kmp, size_t *lps,
                    size_t *quantidade, Comparacoes *fb, Comparacoes *km)
{
    size_t a, b, c, d;
    a = forca_bruta(texto, n, padrao, m, pos_fb);
    b = kmp(texto, n, padrao, m, pos_kmp, lps);
    if (a != b || memcmp(pos_fb, pos_kmp, a * sizeof(size_t)) != 0)
        return 0;

    /* Contagem em novas execucoes, sem cronometro. */
    c = forca_bruta_contada(texto, n, padrao, m, pos_fb, fb);
    d = kmp_contado(texto, n, padrao, m, pos_kmp, lps, km);
    if (a != c || a != d || memcmp(pos_fb, pos_kmp, a * sizeof(size_t)) != 0)
        return 0;
    *quantidade = a;
    return 1;
}

int executar_desempenho(const char *nome_csv)
{
    const size_t tamanhos_texto[] = {10000, 50000, 100000, 250000, 500000, 1000000};
    const size_t tamanhos_padrao[] = {8, 32, 128};
    const char *cenarios[] = {"aleatorio", "repetitivo", "sobrepostas"};
    unsigned char *texto, padrao[128];
    size_t *pos_fb, *pos_kmp, lps[128];
    size_t t, p, n, m, quantidade;
    int cenario, sucesso = 1;
    Medicao tempo_fb, tempo_kmp;
    Comparacoes comparacoes_fb, comparacoes_kmp;
    FILE *csv;

    texto = malloc(1000000);
    pos_fb = malloc(1000000 * sizeof(size_t));
    pos_kmp = malloc(1000000 * sizeof(size_t));
    if (texto == NULL || pos_fb == NULL || pos_kmp == NULL) {
        fprintf(stderr, "Memoria insuficiente para os testes.\n");
        free(texto);
        free(pos_fb);
        free(pos_kmp);
        return 0;
    }

    csv = fopen(nome_csv, "w");
    if (csv == NULL) {
        perror(nome_csv);
        free(texto);
        free(pos_fb);
        free(pos_kmp);
        return 0;
    }
    fprintf(csv, "cenario,n,m,ocorrencias,tempo_fb_ms,tempo_kmp_ms,"
            "comparacoes_fb,comparacoes_kmp_busca,comparacoes_kmp_lps,"
            "comparacoes_kmp_total,repeticoes_fb,repeticoes_kmp,semente\n");

    for (cenario = 0; cenario < 3 && sucesso; cenario++) {
        for (p = 0; p < 3 && sucesso; p++) {
            m = tamanhos_padrao[p];
            for (t = 0; t < 6 && sucesso; t++) {
                n = tamanhos_texto[t];
                gerar_caso(cenario, texto, n, padrao, m);
                if (!conferir(texto, n, padrao, m, pos_fb, pos_kmp, lps,
                              &quantidade, &comparacoes_fb, &comparacoes_kmp)) {
                    fprintf(stderr, "Resultados divergentes: %s, n=%zu, m=%zu.\n",
                            cenarios[cenario], n, m);
                    sucesso = 0;
                    break;
                }

                /* Alterna a ordem para reduzir o favorecimento sistematico. */
                if (t % 2 == 0) {
                    tempo_fb = medir_tempo(0, texto, n, padrao, m, pos_fb, lps);
                    tempo_kmp = medir_tempo(1, texto, n, padrao, m, pos_kmp, lps);
                } else {
                    tempo_kmp = medir_tempo(1, texto, n, padrao, m, pos_kmp, lps);
                    tempo_fb = medir_tempo(0, texto, n, padrao, m, pos_fb, lps);
                }
                if (tempo_fb.tempo_ms < 0.0 || tempo_kmp.tempo_ms < 0.0) {
                    fprintf(stderr, "Nao foi possivel medir o tempo.\n");
                    sucesso = 0;
                    break;
                }
                fprintf(csv, "%s,%zu,%zu,%zu,%.9f,%.9f,%llu,%llu,%llu,%llu,%zu,%zu,2026\n",
                        cenarios[cenario], n, m, quantidade,
                        tempo_fb.tempo_ms, tempo_kmp.tempo_ms,
                        comparacoes_fb.busca, comparacoes_kmp.busca,
                        comparacoes_kmp.preprocessamento,
                        comparacoes_kmp.busca + comparacoes_kmp.preprocessamento,
                        tempo_fb.repeticoes, tempo_kmp.repeticoes);
                printf("%-11s n=%7zu m=%3zu | FB=%9.5f ms KMP=%9.5f ms | %zu ocorrencias\n",
                       cenarios[cenario], n, m, tempo_fb.tempo_ms,
                       tempo_kmp.tempo_ms, quantidade);
                fflush(stdout);
            }
        }
    }
    if (ferror(csv))
        sucesso = 0;
    if (fclose(csv) != 0)
        sucesso = 0;
    free(texto);
    free(pos_fb);
    free(pos_kmp);
    if (sucesso)
        printf("\n54 casos conferidos. CSV salvo em: %s\n", nome_csv);
    else
        fprintf(stderr, "Os testes nao terminaram. O CSV pode estar incompleto.\n");
    return sucesso;
}
