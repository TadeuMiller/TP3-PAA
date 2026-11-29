#ifndef FREQUENCIAS_H
#define FREQUENCIAS_H

#include <stddef.h>
#include <stdio.h>

#define FREQ_ALFABETO_BYTES 256
#define FREQ_TOP_PADRAO 3

typedef struct {
    size_t contagem[FREQ_ALFABETO_BYTES];
    size_t total;
} Frequencias;

typedef struct {
    unsigned int chave;       /* Deslocamento efetivo: 0 a 255. */
    double distancia;         /* 0 = melhor aderencia; 1 = pior. */
    double percentual_letras; /* Letras ASCII apos desfazer a chave. */
} EstimativaChave;

/* Aceita bytes arbitrarios, inclusive NUL. NULL so e valido com n == 0.
   Retorna 1 em sucesso, 0 em caso de argumento invalido. */
int frequencias_calcular(const unsigned char *dados, size_t n, Frequencias *freq);

/* Percentuais sobre todos os bytes; arquivo vazio retorna 0. */
double frequencias_percentual(const Frequencias *freq, unsigned int byte);

/* Imprime as 256 linhas (inclusive zeros), em ordem de byte, e o total.
   Retorna 1 em sucesso; 0 se houver erro de escrita ou argumento invalido. */
int frequencias_imprimir(FILE *saida, const Frequencias *freq);

/* Testa os 256 shifts de byte: cifrado = (original + chave) mod 256.
   Ordena por distancia crescente e, em empate, por chave crescente.
   Devolve quantas estimativas foram escritas (ate capacidade e 256).
   Sem dados, retorna 0. freq deve vir de frequencias_calcular. */
size_t frequencias_estimar_chaves(const Frequencias *freq,
                                  EstimativaChave *ranking, size_t capacidade);

/* Representante canonico de uma chave inteira (inclusive negativa). */
unsigned int frequencias_normalizar_chave(int chave);

/* Exibe histograma, melhor palpite, top 3 e chave real, nesta ordem.
   A chave real NAO participa da estimativa. Retorna 1 em sucesso. */
int frequencias_exibir_analise(FILE *saida, const unsigned char *cifrado,
                              size_t n, int chave_real);

#endif
