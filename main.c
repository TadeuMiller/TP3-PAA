#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "desempenho.h"

static int ler_linha(const char *mensagem, char *destino, int capacidade)
{
    size_t tamanho;
    int caractere;
    printf("%s", mensagem);
    if (fgets(destino, capacidade, stdin) == NULL)
        return 0;
    tamanho = strlen(destino);
    if (tamanho > 0 && destino[tamanho - 1] == '\n') {
        destino[--tamanho] = '\0';
    } else if (!feof(stdin)) {
        while ((caractere = getchar()) != '\n' && caractere != EOF) { }
        fprintf(stderr, "Entrada muito longa. Limite: %d bytes.\n", capacidade - 2);
        return 0;
    }
    if (tamanho > 0 && destino[tamanho - 1] == '\r')
        destino[tamanho - 1] = '\0';
    return 1;
}

static unsigned char *ler_arquivo(const char *nome, size_t *tamanho)
{
    FILE *arquivo = fopen(nome, "rb");
    unsigned char *texto;
    long bytes;
    if (arquivo == NULL) {
        perror(nome);
        return NULL;
    }
    if (fseek(arquivo, 0, SEEK_END) != 0 || (bytes = ftell(arquivo)) < 0) {
        fprintf(stderr, "Nao foi possivel obter o tamanho do arquivo.\n");
        fclose(arquivo);
        return NULL;
    }
    if ((unsigned long long)bytes >= (unsigned long long)SIZE_MAX ||
        fseek(arquivo, 0, SEEK_SET) != 0) {
        fprintf(stderr, "Arquivo grande demais ou impossivel de reposicionar.\n");
        fclose(arquivo);
        return NULL;
    }
    *tamanho = (size_t)bytes;
    texto = malloc(*tamanho + 1);
    if (texto == NULL || fread(texto, 1, *tamanho, arquivo) != *tamanho) {
        fprintf(stderr, "Falha ao ler o arquivo ou memoria insuficiente.\n");
        free(texto);
        fclose(arquivo);
        return NULL;
    }
    texto[*tamanho] = '\0';
    fclose(arquivo);
    return texto;
}

static int buscar_arquivo(const char *nome, const char *padrao_digitado)
{
    unsigned char *texto;
    const unsigned char *padrao = (const unsigned char *)padrao_digitado;
    size_t n, m = strlen(padrao_digitado), quantidade, outra, i;
    size_t *pos_fb, *pos_kmp, *lps;
    Comparacoes fb, km;
    Medicao tempo_fb, tempo_kmp;
    int sucesso = 0;

    if (m == 0) {
        fprintf(stderr, "O padrao nao pode ser vazio.\n");
        return 0;
    }
    texto = ler_arquivo(nome, &n);
    if (texto == NULL)
        return 0;
    if (n > SIZE_MAX / sizeof(size_t) || m > SIZE_MAX / sizeof(size_t)) {
        fprintf(stderr, "Tamanho excede a capacidade de memoria.\n");
        free(texto);
        return 0;
    }
    pos_fb = malloc((n == 0 ? 1 : n) * sizeof(size_t));
    pos_kmp = malloc((n == 0 ? 1 : n) * sizeof(size_t));
    lps = malloc(m * sizeof(size_t));
    if (pos_fb == NULL || pos_kmp == NULL || lps == NULL) {
        fprintf(stderr, "Memoria insuficiente.\n");
        goto liberar;
    }

    /* Primeiro confere as ocorrencias, fora dos trechos cronometrados. */
    quantidade = forca_bruta(texto, n, padrao, m, pos_fb);
    outra = kmp(texto, n, padrao, m, pos_kmp, lps);
    if (quantidade != outra || memcmp(pos_fb, pos_kmp, quantidade * sizeof(size_t)) != 0) {
        fprintf(stderr, "Os algoritmos produziram resultados diferentes.\n");
        goto liberar;
    }

    tempo_fb = medir_tempo(0, texto, n, padrao, m, pos_fb, lps);
    tempo_kmp = medir_tempo(1, texto, n, padrao, m, pos_kmp, lps);
    if (tempo_fb.tempo_ms < 0.0 || tempo_kmp.tempo_ms < 0.0) {
        fprintf(stderr, "Falha no relogio usado para medir o tempo.\n");
        goto liberar;
    }

    forca_bruta_contada(texto, n, padrao, m, pos_fb, &fb);
    kmp_contado(texto, n, padrao, m, pos_kmp, lps, &km);
    printf("\nTexto: %zu bytes | Padrao: %zu bytes\n", n, m);
    printf("Ocorrencias: %zu\nPosicoes (base zero, em bytes):", quantidade);
    for (i = 0; i < quantidade; i++)
        printf(" %zu", pos_fb[i]);
    if (quantidade == 0)
        printf(" nenhuma");
    printf("\n\nForca bruta: %.6f ms | comparacoes: %llu\n",
           tempo_fb.tempo_ms, fb.busca);
    printf("KMP:         %.6f ms | comparacoes: %llu (busca) + %llu (LPS) = %llu\n",
           tempo_kmp.tempo_ms, km.busca, km.preprocessamento,
           km.busca + km.preprocessamento);
    printf("Media por busca; contagens obtidas em execucoes separadas.\n");
    sucesso = 1;

liberar:
    free(texto);
    free(pos_fb);
    free(pos_kmp);
    free(lps);
    return sucesso;
}

int main(int argc, char *argv[])
{
    char opcao[32], arquivo[4096], padrao[1024];
    if (argc == 4 && strcmp(argv[1], "--buscar") == 0)
        return buscar_arquivo(argv[2], argv[3]) ? EXIT_SUCCESS : EXIT_FAILURE;
    if ((argc == 2 || argc == 3) && strcmp(argv[1], "--testes") == 0)
        return executar_desempenho(argc == 3 ? argv[2] : "resultados.csv")
            ? EXIT_SUCCESS : EXIT_FAILURE;
    if (argc != 1) {
        fprintf(stderr, "Uso: %s [--buscar arquivo padrao | --testes [saida.csv]]\n", argv[0]);
        return EXIT_FAILURE;
    }

    while (1) {
        printf("\n1 - Buscar padrao em arquivo\n2 - Executar testes e exportar CSV\n0 - Sair\n");
        if (!ler_linha("Opcao: ", opcao, sizeof(opcao)))
            break;
        if (strcmp(opcao, "0") == 0)
            break;
        if (strcmp(opcao, "1") == 0) {
            if (!ler_linha("Nome do arquivo (sem aspas): ", arquivo, sizeof(arquivo)) ||
                !ler_linha("Padrao: ", padrao, sizeof(padrao)))
                continue;
            buscar_arquivo(arquivo, padrao);
        } else if (strcmp(opcao, "2") == 0) {
            executar_desempenho("resultados.csv");
        } else {
            printf("Opcao invalida.\n");
        }
    }
    return EXIT_SUCCESS;
}
