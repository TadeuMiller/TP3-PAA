# Validação local da atualização

Ambiente: Linux, GCC 14.2.0, C11 com `-O2 -Wall -Wextra -Wpedantic`.

Resultado de `make all test`:

```text
KMP/forca bruta/oraculo: 34195 casos aprovados + 2 contagens manuais.
Frequencias e ranking: 516 casos aprovados.
TOTAL: 34713 verificacoes de casos aprovadas.
```

A mesma bateria passou compilada com Clang, `-Werror -fsanitize=address,undefined`, sem diagnóstico dos sanitizadores. Os casos de busca abrangem 32.193 pares binários exaustivos, 2.000 pseudoaleatórios e dois repetitivos maiores. Os 516 casos de frequências incluem 512 combinações de amostra e chave, além de quatro grupos de verificações de borda. O ranking acertou a primeira posição nas duas amostras para todas as 256 chaves; isso não é uma estimativa de acurácia geral.

Uma nova execução de `./tp3 --testes` no Linux concluiu 54 combinações. O arquivo `testes/resultados_linux.csv` contém essa execução. Todos os cenários, tamanhos, ocorrências e contagens de comparações coincidiram com o CSV original da Pessoa 2. Os tempos são independentes e não substituem os valores Windows originais usados no relatório.

Ainda não foi executado o novo módulo em Windows nem testada a integração com a cifra da Pessoa 3, que não existia no ZIP recebido.
