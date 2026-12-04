# Pessoa 3 — Cifra e integração

O menu oferece três operações:

- **3:** cifra um arquivo com a chave inteira informada.
- **4:** decifra um arquivo com a chave usada na cifra.
- **5:** cifra com uma chave aleatória entre 0 e 255 e exibe a análise de frequências, a chave estimada e a chave real.

Em cada operação, informe os caminhos do arquivo de entrada e do arquivo de saída. O resultado é salvo em modo binário e exibido no terminal em hexadecimal. A transformação é aplicada a todos os bytes: `C = (B + chave) mod 256`; para decifrar, `B = (C - chave) mod 256`. Após cifrar, o programa confere byte a byte se a decifragem recupera o conteúdo original.

Compile na raiz do projeto com `make`. A estimativa de chave depende da distribuição de letras do texto e pode ser imprecisa em arquivos curtos ou não textuais.
