CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS = -I.

ifeq ($(OS),Windows_NT)
EXE = .exe
RM_ARQ = cmd /C del /Q
else
EXE =
RM_ARQ = rm -f
endif

PROGRAMA = tp3$(EXE)
TESTE = teste_pessoa1$(EXE)
FONTES = main.c forca_bruta.c kmp_referencia.c desempenho.c frequencias.c cifra.c
CABECALHOS = busca.h desempenho.h frequencias.h cifra.h

.PHONY: all test clean
all: $(PROGRAMA)

$(PROGRAMA): $(FONTES) $(CABECALHOS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(FONTES) -o $@

$(TESTE): testes/teste_pessoa1.c forca_bruta.c kmp_referencia.c frequencias.c busca.h frequencias.h
	$(CC) $(CPPFLAGS) $(CFLAGS) testes/teste_pessoa1.c forca_bruta.c kmp_referencia.c frequencias.c -o $@

test: $(TESTE)
	./$(TESTE)

clean:
	$(RM_ARQ) $(PROGRAMA) $(TESTE)
