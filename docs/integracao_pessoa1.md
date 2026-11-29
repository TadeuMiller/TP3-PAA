# TP3 — atualização da Pessoa 1

## Decisão sobre o KMP

O ZIP inicial já contém `kmp_referencia.c` com KMP clássico, LPS e uma variante com contagem de comparações. Após revisão e validação independente, foi mantido **sem alterações**. Não crie outro `kmp.c` com as mesmas funções: isso causaria símbolos duplicados e poderia invalidar as medições. `busca.h`, `main.c`, `desempenho.c`, `forca_bruta.c`, `resultados.csv`, `graficos/` e os demais arquivos existentes também permanecem intactos.

## Contrato para a Pessoa 3

A cifra proposta atua sobre bytes de 8 bits, não somente sobre letras. É indispensável que o módulo de cifra siga o mesmo contrato: `C = (B + k) mod 256` e `B = (C - k) mod 256`. A função `frequencias_normalizar_chave(int)` converte qualquer inteiro para 0..255. Use `unsigned char`, leitura/escrita em modo binário e comprimento explícito (`size_t`), nunca `strlen()` sobre conteúdo cifrado. A chave aleatória deve ser preferencialmente sorteada no intervalo 0..255; se for outro inteiro, informe a chave sorteada e sua equivalente efetiva. Confirme esse contrato com o grupo antes de integrar.

O módulo já está pronto para ser chamado pela interface da Pessoa 3, com uma função de exibição completa. Basta incluir `frequencias.h` e, no modo aleatório, chamar:

```c
if (!frequencias_exibir_analise(stdout, cifrado, n, chave_real)) {
    fprintf(stderr, "Falha na analise de frequencias.\n");
    /* Tratar erro na interface e liberar os recursos. */
}
```

Passe os **bytes já cifrados**, seu comprimento e a chave sorteada. A estimativa não recebe a chave real; a chave real é usada apenas para a exibição final. A tabela considera todos os 256 bytes; o ranking agrega letras ASCII maiúsculas e minúsculas. A distância não é uma probabilidade. Textos curtos, acentos UTF-8 e dados não textuais podem dificultar a estimação. Em um arquivo vazio, não há chute válido. No caso de empates, a menor chave vem primeiro.

O `Makefile` compila o projeto atual. A Pessoa 3 deve acrescentar seus novos `.c` e `.h` às variáveis `FONTES` e `CABECALHOS` quando integrar. A função já está implementada em `frequencias.c`, mas ainda não é chamada pelo `main.c` atual para evitar conflitos com o trabalho da Pessoa 3.

## Teste no Windows (PowerShell, na raiz do projeto)

```powershell
gcc -I. -std=c11 -O2 -Wall -Wextra -Wpedantic main.c forca_bruta.c kmp_referencia.c desempenho.c frequencias.c -o tp3.exe
gcc -I. -std=c11 -O2 -Wall -Wextra -Wpedantic testes/teste_pessoa1.c forca_bruta.c kmp_referencia.c frequencias.c -o teste_pessoa1.exe
.\teste_pessoa1.exe
.\tp3.exe --testes resultados_windows_pessoa1.csv
```

Alternativa no Linux: `make all test` e `./tp3 --testes resultados_linux_novo.csv`. Não sobrescreva o `resultados.csv` do colega. Os testes unitários não exigem bibliotecas externas. Ao testar no Windows, envie a saída do terminal e, se possível, o CSV novo. Os executáveis são locais e não devem ser commitados.

## Relatório

`docs/relatorio.tex` consolida o código de busca, as medições Windows da Pessoa 2 e a análise de frequências, incluindo os três gráficos originais já no repositório. Compile na pasta `docs` com `pdflatex relatorio.tex` duas vezes, ou no Overleaf importe o projeto, selecione `docs/relatorio.tex` como documento principal e use pdfLaTeX. A versão está marcada como preliminar: confirmar nomes/matrículas e diretrizes de documentação, incluir os resultados da Pessoa 3 e revisar o projeto integrado antes de entregar. O PDF preliminar é fornecido separadamente; o código-fonte LaTeX deve ir ao Git.
