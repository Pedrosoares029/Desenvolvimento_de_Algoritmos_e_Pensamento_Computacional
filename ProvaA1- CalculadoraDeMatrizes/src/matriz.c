#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"
#include "utilidades.h"

Matriz *matriz_criar(int linhas, int colunas) {
    Matriz *matriz = malloc(sizeof(Matriz));
    if (!matriz) return NULL;

    matriz->linhas = linhas;
    matriz->colunas = colunas;
    matriz->dados = calloc((size_t)linhas * (size_t)colunas, sizeof(double));

    if (!matriz->dados) {
        free(matriz);
        return NULL;
    }
    return matriz;
}

Matriz *matriz_clonar(const Matriz *origem) {
    if (!origem) return NULL;

    Matriz *copia = matriz_criar(origem->linhas, origem->colunas);
    if (!copia) return NULL;

    for (int i = 0; i < origem->linhas * origem->colunas; i++)
        copia->dados[i] = origem->dados[i];

    return copia;
}

void matriz_liberar(Matriz *matriz) {
    if (matriz) {
        free(matriz->dados);
        free(matriz);
    }
}

int matriz_ler(Matriz *matriz, int numero) {
    char mensagem[100];

    if (!matriz) return 0;

    printf("\n---------- MATRIZ %d ----------\n", numero);
    printf("Informe os elementos da matriz.\n");

    for (int i = 0; i < matriz->linhas; i++) {
        for (int j = 0; j < matriz->colunas; j++) {
            snprintf(mensagem, sizeof(mensagem),
                     "Elemento [%d][%d]: ", i + 1, j + 1);
            matriz->dados[i * matriz->colunas + j] = ler_decimal(mensagem);
        }
    }
    return 1;
}

void matriz_exibir(const Matriz *matriz) {
    if (!matriz) return;

    for (int i = 0; i < matriz->linhas; i++) {
        printf("| ");
        for (int j = 0; j < matriz->colunas; j++) {
            printf("%10.3f ", matriz->dados[i * matriz->colunas + j]);
        }
        printf("|\n");
    }
}
