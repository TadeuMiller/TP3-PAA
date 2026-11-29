#include "frequencias.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(CHAR_BIT == 8 && UCHAR_MAX == 255,
               "A cifra de deslocamento requer bytes de 8 bits.");

/* Tabela fornecida pelo professor no enunciado, na ordem a..z.
   Os valores sao normalizados pela soma para compensar arredondamentos. */
static const double portugues[26] = {
    14.63, 1.04, 3.88, 4.99, 12.57, 1.02, 1.30, 1.28, 6.18,
    0.40, 0.02, 2.78, 4.74, 5.05, 10.73, 2.52, 1.20, 6.53,
    7.81, 4.34, 4.63, 1.67, 0.01, 0.21, 0.01, 0.47
};

int frequencias_calcular(const unsigned char *dados, size_t n, Frequencias *freq)
{
    size_t i;
    if (freq == NULL || (dados == NULL && n != 0))
        return 0;
    memset(freq, 0, sizeof(*freq));
    for (i = 0; i < n; ++i)
        ++freq->contagem[dados[i]];
    freq->total = n;
    return 1;
}

double frequencias_percentual(const Frequencias *freq, unsigned int byte)
{
    if (freq == NULL || freq->total == 0 || byte >= FREQ_ALFABETO_BYTES)
        return 0.0;
    return 100.0 * ((double)freq->contagem[byte] / (double)freq->total);
}

int frequencias_imprimir(FILE *saida, const Frequencias *freq)
{
    unsigned int b;
    if (saida == NULL || freq == NULL)
        return 0;
    if (fprintf(saida, "Byte  Hex   Caractere  Contagem        Frequencia (%%)\n") < 0)
        return 0;
    for (b = 0; b < FREQ_ALFABETO_BYTES; ++b) {
        char rotulo[8];
        /* Evita emitir bytes de controle ou sequencias UTF-8 invalidas. */
        if (b == 0) strcpy(rotulo, "NUL");
        else if (b == 9) strcpy(rotulo, "TAB");
        else if (b == 10) strcpy(rotulo, "LF");
        else if (b == 13) strcpy(rotulo, "CR");
        else if (b == 32) strcpy(rotulo, "ESPACO");
        else if (b >= 33 && b <= 126) {
            rotulo[0] = (char)b;
            rotulo[1] = '\0';
        } else strcpy(rotulo, "-");
        if (fprintf(saida, "%3u   %02X    %-9s  %-14zu  %10.6f\n",
                    b, b, rotulo, freq->contagem[b],
                    frequencias_percentual(freq, b)) < 0)
            return 0;
    }
    return fprintf(saida, "Total: %zu bytes\n", freq->total) >= 0 && !ferror(saida);
}

unsigned int frequencias_normalizar_chave(int chave)
{
    int resto = chave % FREQ_ALFABETO_BYTES;
    return (unsigned int)(resto < 0 ? resto + FREQ_ALFABETO_BYTES : resto);
}

static double absoluto(double x)
{
    return x < 0.0 ? -x : x;
}

static int comparar(const void *a, const void *b)
{
    const EstimativaChave *x = a, *y = b;
    if (x->distancia < y->distancia) return -1;
    if (x->distancia > y->distancia) return 1;
    return (x->chave > y->chave) - (x->chave < y->chave);
}

size_t frequencias_estimar_chaves(const Frequencias *freq,
                                  EstimativaChave *ranking, size_t capacidade)
{
    EstimativaChave candidatos[FREQ_ALFABETO_BYTES];
    unsigned int k, i;
    double soma_ref = 0.0;
    if (freq == NULL || freq->total == 0 || ranking == NULL || capacidade == 0)
        return 0;
    for (i = 0; i < 26; ++i)
        soma_ref += portugues[i];

    for (k = 0; k < FREQ_ALFABETO_BYTES; ++k) {
        size_t letras = 0;
        double distancia = 0.0, cobertura;
        for (i = 0; i < 26; ++i) {
            /* Histograma da hipotetica decifragem, sem copiar o arquivo.
               ASCII minusculo e maiusculo sao agregados apenas no ranking. */
            size_t quantidade = freq->contagem[(97u + i + k) % 256u]
                              + freq->contagem[(65u + i + k) % 256u];
            double observado = (double)quantidade / (double)freq->total;
            letras += quantidade;
            distancia += absoluto(observado - portugues[i] / soma_ref);
        }
        cobertura = (double)letras / (double)freq->total;
        /* Distancia de variacao total: inclui a classe "outros".
           Penaliza candidatos que explicam apenas uma fracao pequena do texto. */
        distancia = 0.5 * (distancia + (1.0 - cobertura));
        if (distancia < 0.0) distancia = 0.0;
        if (distancia > 1.0) distancia = 1.0;
        candidatos[k].chave = k;
        candidatos[k].distancia = distancia;
        candidatos[k].percentual_letras = 100.0 * cobertura;
    }
    qsort(candidatos, FREQ_ALFABETO_BYTES, sizeof(candidatos[0]), comparar);
    if (capacidade > FREQ_ALFABETO_BYTES) capacidade = FREQ_ALFABETO_BYTES;
    memcpy(ranking, candidatos, capacidade * sizeof(*ranking));
    return capacidade;
}

int frequencias_exibir_analise(FILE *saida, const unsigned char *cifrado,
                              size_t n, int chave_real)
{
    Frequencias freq;
    EstimativaChave top[FREQ_TOP_PADRAO];
    size_t i, quantidade;
    if (!frequencias_calcular(cifrado, n, &freq) ||
        !frequencias_imprimir(saida, &freq))
        return 0;
    quantidade = frequencias_estimar_chaves(&freq, top, FREQ_TOP_PADRAO);
    if (quantidade == 0) {
        if (fprintf(saida, "Arquivo vazio: nao ha dados para estimar a chave.\n") < 0)
            return 0;
    } else {
        if (fprintf(saida, "Chave estimada: %u\nTres chaves mais provaveis "
                           "(menor distancia = melhor):\n", top[0].chave) < 0)
            return 0;
        for (i = 0; i < quantidade; ++i)
            if (fprintf(saida, "%zu. %u | distancia %.6f | letras %.2f%%\n",
                        i + 1, top[i].chave, top[i].distancia,
                        top[i].percentual_letras) < 0)
                return 0;
    }
    return fprintf(saida, "Chave real: %d (efetiva: %u)\n", chave_real,
                   frequencias_normalizar_chave(chave_real)) >= 0 && !ferror(saida);
}
