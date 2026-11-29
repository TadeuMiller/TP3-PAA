#include "busca.h"
#include "frequencias.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long casos_busca, casos_freq;
#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr, "FALHA linha %d: %s\n", __LINE__, #expr); exit(EXIT_FAILURE); \
} } while (0)

/* Oraculo independente por memcmp; inclui bytes nulos. */
static void conferir_busca(const unsigned char *t, size_t n,
                           const unsigned char *p, size_t m)
{
    size_t esperado[512], pos[512], fb[512], lps[512], a = 0, b, i, j;
    Comparacoes c, d;
    if (m != 0 && m <= n)
        for (i = 0; i <= n - m; ++i)
            if (memcmp(t + i, p, m) == 0) esperado[a++] = i;
    b = kmp(t, n, p, m, pos, lps);
    CHECK(a == b && memcmp(esperado, pos, a * sizeof(size_t)) == 0);
    if (m && m <= n) {
        /* Calcula cada entrada LPS por enumeracao de prefixos/sufixos. */
        for (i = 0; i < m; ++i) {
            size_t maior = 0;
            for (j = 1; j <= i; ++j)
                if (memcmp(p, p + i + 1 - j, j) == 0) maior = j;
            CHECK(lps[i] == maior);
        }
    }
    b = kmp_contado(t, n, p, m, pos, lps, &c);
    CHECK(a == b && memcmp(esperado, pos, a * sizeof(size_t)) == 0);
    b = forca_bruta(t, n, p, m, fb);
    CHECK(a == b && memcmp(esperado, fb, a * sizeof(size_t)) == 0);
    b = forca_bruta_contada(t, n, p, m, fb, &d);
    CHECK(a == b && memcmp(esperado, fb, a * sizeof(size_t)) == 0);
    CHECK(d.preprocessamento == 0);
    CHECK(c.busca <= 2*n && c.preprocessamento <= 2*m);
    if (m == 0 || m > n) CHECK(c.busca == 0 && c.preprocessamento == 0 && d.busca == 0);
    else CHECK(d.busca <= (n-m+1)*m);
    ++casos_busca;
}

static unsigned long estado = 2026;
static unsigned int aleatorio(void)
{
    estado = (estado * 1664525UL + 1013904223UL) & 0xffffffffUL;
    return (unsigned int)(estado >> 16);
}

static void testar_busca(void)
{
    unsigned char t[512], p[512];
    size_t n, m, a, b, i, r, pos[8], lps[8];
    Comparacoes c;
    for (n = 0; n <= 8; ++n) for (a = 0; a < ((size_t)1 << n); ++a) {
        for (i = 0; i < n; ++i) t[i] = (unsigned char)((a >> i) & 1);
        for (m = 0; m <= 5; ++m) for (b = 0; b < ((size_t)1 << m); ++b) {
            for (i = 0; i < m; ++i) p[i] = (unsigned char)((b >> i) & 1);
            conferir_busca(t, n, p, m);
        }
    }
    for (r = 0; r < 2000; ++r) {
        unsigned int alfabeto = (r % 2 == 0) ? 4u : 256u;
        n = aleatorio() % 257u;
        m = aleatorio() % 65u;
        for (i = 0; i < n; ++i) t[i] = (unsigned char)(aleatorio() % alfabeto);
        for (i = 0; i < m; ++i) p[i] = (unsigned char)(aleatorio() % alfabeto);
        if (r % 3 == 0 && m && m <= n) memcpy(t + n - m, p, m);
        conferir_busca(t, n, p, m);
    }
    memset(t, 'a', sizeof(t)); memset(p, 'a', sizeof(p));
    conferir_busca(t, 512, p, 128);
    t[511] = p[127] = 'b'; conferir_busca(t, 512, p, 128);
    CHECK(kmp_contado((const unsigned char *)"aaaaa", 5,
                     (const unsigned char *)"aaa", 3, pos, lps, &c) == 3);
    CHECK(c.busca == 5 && c.preprocessamento == 2);
    CHECK(kmp_contado((const unsigned char *)"aaaab", 5,
                     (const unsigned char *)"aab", 3, pos, lps, &c) == 1);
    CHECK(c.busca == 7 && c.preprocessamento == 3 && pos[0] == 2);
}

static double absd(double x) { return x < 0 ? -x : x; }

static void testar_frequencias(void)
{
    /* Contagens proporcionais aos valores do enunciado, em centesimos. */
    const unsigned int pesos[26] = {1463,104,388,499,1257,102,130,128,618,40,2,278,474,
                                    505,1073,252,120,653,781,434,463,167,1,21,1,47};
    unsigned char original[11000], cifrado[11000], bytes[256];
    const unsigned char amostra[] = {0, 255, 128, 10, 'a', 'a', 'A', ' '};
    const unsigned char frase[] = "A universidade promove a pesquisa e a educacao. "
        "O desenvolvimento de algoritmos exige analise, criatividade e conhecimento. "
        "A ciencia da computacao estuda solucoes para problemas e transforma a sociedade. "
        "Em uma atividade de pesquisa, os estudantes analisam os resultados e apresentam "
        "as conclusoes de maneira clara, organizada e fundamentada.";
    Frequencias f;
    EstimativaChave top[256];
    size_t i, j, n = 0, q, total;
    unsigned int k;
    double soma;
    FILE *arquivo;
    char linha[160];
    CHECK(frequencias_calcular(NULL, 0, &f) && f.total == 0);
    CHECK(frequencias_percentual(&f, 0) == 0 && frequencias_estimar_chaves(&f, top, 3) == 0);
    CHECK(!frequencias_calcular(NULL, 1, &f));
    CHECK(!frequencias_calcular(amostra, sizeof(amostra), NULL));
    ++casos_freq;
    CHECK(frequencias_calcular(amostra, sizeof(amostra), &f));
    CHECK(f.contagem[0] == 1 && f.contagem[255] == 1 && f.contagem['a'] == 2);
    CHECK(frequencias_percentual(&f, 'a') == 25.0 && frequencias_percentual(&f, 256) == 0);
    CHECK(frequencias_percentual(NULL, 0) == 0 && frequencias_estimar_chaves(NULL, top, 3) == 0);
    CHECK(frequencias_estimar_chaves(&f, NULL, 3) == 0 && frequencias_estimar_chaves(&f, top, 0) == 0);
    arquivo = tmpfile(); CHECK(arquivo != NULL);
    CHECK(frequencias_imprimir(arquivo, &f)); rewind(arquivo);
    q = 0; while (fgets(linha, sizeof(linha), arquivo)) ++q;
    CHECK(q == 258 && strcmp(linha, "Total: 8 bytes\n") == 0); fclose(arquivo);
    arquivo = tmpfile(); CHECK(arquivo != NULL);
    CHECK(frequencias_exibir_analise(arquivo, NULL, 0, -1)); rewind(arquivo);
    q = 0; while (fgets(linha, sizeof(linha), arquivo)) ++q;
    CHECK(q == 260 && strcmp(linha, "Chave real: -1 (efetiva: 255)\n") == 0);
    fclose(arquivo);
    arquivo = tmpfile(); CHECK(arquivo != NULL);
    CHECK(frequencias_exibir_analise(arquivo, amostra, sizeof(amostra), 300)); rewind(arquivo);
    q = 0; while (fgets(linha, sizeof(linha), arquivo)) ++q;
    CHECK(q == 264 && strcmp(linha, "Chave real: 300 (efetiva: 44)\n") == 0);
    fclose(arquivo);
    CHECK(!frequencias_exibir_analise(NULL, amostra, sizeof(amostra), 0));
    ++casos_freq;
    for (i = 0; i < 256; ++i) bytes[i] = (unsigned char)i;
    CHECK(frequencias_calcular(bytes, sizeof(bytes), &f));
    soma = 0; for (i = 0; i < 256; ++i) { CHECK(f.contagem[i] == 1); soma += frequencias_percentual(&f, (unsigned)i); }
    CHECK(absd(soma-100.0) < 1e-10);
    CHECK(frequencias_estimar_chaves(&f, top, 256) == 256);
    for (i = 0; i < 256; ++i) CHECK(top[i].chave == i); /* empate deterministico */
    ++casos_freq;
    CHECK(frequencias_normalizar_chave(-1) == 255 && frequencias_normalizar_chave(256) == 0);
    CHECK(frequencias_normalizar_chave(INT_MIN) == (unsigned char)INT_MIN);
    CHECK(frequencias_normalizar_chave(INT_MAX) == (unsigned char)INT_MAX);
    ++casos_freq;
    for (i = 0; i < 26; ++i) for (j = 0; j < pesos[i]; ++j)
        original[n++] = (unsigned char)((j % 5 == 0 ? 'A' : 'a') + i);
    CHECK(n <= sizeof(original));
    for (k = 0; k < 256; ++k) {
        for (i = 0; i < n; ++i) cifrado[i] = (unsigned char)(original[i] + k);
        CHECK(frequencias_calcular(cifrado, n, &f));
        CHECK(frequencias_estimar_chaves(&f, top, 256) == 256);
        CHECK(top[0].chave == k && top[0].distancia < 1e-10);
        for (i = 1; i < 256; ++i) CHECK(top[i-1].distancia <= top[i].distancia);
        CHECK(frequencias_estimar_chaves(&f, top, 3) == 3 && top[0].chave == k);
        ++casos_freq;
    }
    n = sizeof(frase)-1;
    for (k = 0; k < 256; ++k) {
        for (i = 0; i < n; ++i) cifrado[i] = (unsigned char)(frase[i]+k);
        CHECK(frequencias_calcular(cifrado, n, &f));
        CHECK(frequencias_estimar_chaves(&f, top, 3) == 3 && top[0].chave == k);
        total = 0; soma = 0;
        for (i = 0; i < 256; ++i) { total += f.contagem[i]; soma += frequencias_percentual(&f, (unsigned)i); }
        CHECK(total == n && absd(soma-100) < 1e-8);
        ++casos_freq;
    }
}

int main(void)
{
    testar_busca(); testar_frequencias();
    printf("KMP/forca bruta/oraculo: %lu casos aprovados + 2 contagens manuais.\n", casos_busca);
    printf("Frequencias e ranking: %lu casos aprovados.\n", casos_freq);
    printf("TOTAL: %lu verificacoes de casos aprovadas.\n", casos_busca + casos_freq + 2);
    return EXIT_SUCCESS;
}
