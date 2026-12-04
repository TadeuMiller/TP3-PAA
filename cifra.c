#include "cifra.h"
#include "frequencias.h"

void cifra_aplicar(const unsigned char *entrada, unsigned char *saida,
                   size_t n, int chave, int decifrar)
{
    size_t i;
    unsigned int deslocamento = frequencias_normalizar_chave(chave);
    if (decifrar)
        deslocamento = (256u - deslocamento) % 256u;
    for (i = 0; i < n; ++i)
        saida[i] = (unsigned char)((entrada[i] + deslocamento) % 256u);
}
