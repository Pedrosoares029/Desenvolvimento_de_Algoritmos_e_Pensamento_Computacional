#include <stdlib.h>
#include <math.h>
#include "operacoes.h"

#define EPSILON 1e-10

Matriz *matriz_somar(const Matriz *a, const Matriz *b) {
    if (!a || !b || a->linhas != b->linhas || a->colunas != b->colunas)
        return NULL;

    Matriz *resultado = matriz_criar(a->linhas, a->colunas);
    if (!resultado) return NULL;

    int total = a->linhas * a->colunas;
    for (int i = 0; i < total; i++)
        resultado->dados[i] = a->dados[i] + b->dados[i];

    return resultado;
}

Matriz *matriz_subtrair(const Matriz *a, const Matriz *b) {
    if (!a || !b || a->linhas != b->linhas || a->colunas != b->colunas)
        return NULL;

    Matriz *resultado = matriz_criar(a->linhas, a->colunas);
    if (!resultado) return NULL;

    int total = a->linhas * a->colunas;
    for (int i = 0; i < total; i++)
        resultado->dados[i] = a->dados[i] - b->dados[i];

    return resultado;
}

Matriz *matriz_multiplicar(const Matriz *a, const Matriz *b) {
    if (!a || !b || a->colunas != b->linhas) return NULL;

    Matriz *resultado = matriz_criar(a->linhas, b->colunas);
    if (!resultado) return NULL;

    for (int i = 0; i < a->linhas; i++) {
        for (int j = 0; j < b->colunas; j++) {
            double soma = 0.0;
            for (int k = 0; k < a->colunas; k++) {
                soma += a->dados[i * a->colunas + k] *
                        b->dados[k * b->colunas + j];
            }
            resultado->dados[i * resultado->colunas + j] = soma;
        }
    }
    return resultado;
}

Matriz *matriz_inverter(const Matriz *matriz) {
    if (!matriz || matriz->linhas != matriz->colunas) return NULL;

    int n = matriz->linhas;
    int largura = 2 * n;
    double *aumentada = calloc((size_t)n * (size_t)largura, sizeof(double));
    if (!aumentada) return NULL;

    /* Monta [A | I]. */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            aumentada[i * largura + j] = matriz->dados[i * n + j];
        aumentada[i * largura + (n + i)] = 1.0;
    }

    /* Gauss-Jordan com pivoteamento parcial. */
    for (int coluna = 0; coluna < n; coluna++) {
        int pivo = coluna;
        double maior = fabs(aumentada[pivo * largura + coluna]);

        for (int linha = coluna + 1; linha < n; linha++) {
            double candidato = fabs(aumentada[linha * largura + coluna]);
            if (candidato > maior) {
                maior = candidato;
                pivo = linha;
            }
        }

        if (maior < EPSILON) {
            free(aumentada);
            return NULL; /* Matriz singular. */
        }

        if (pivo != coluna) {
            for (int j = 0; j < largura; j++) {
                double temporario = aumentada[coluna * largura + j];
                aumentada[coluna * largura + j] = aumentada[pivo * largura + j];
                aumentada[pivo * largura + j] = temporario;
            }
        }

        double valor_pivo = aumentada[coluna * largura + coluna];
        for (int j = 0; j < largura; j++)
            aumentada[coluna * largura + j] /= valor_pivo;

        for (int linha = 0; linha < n; linha++) {
            if (linha == coluna) continue;

            double fator = aumentada[linha * largura + coluna];
            for (int j = 0; j < largura; j++)
                aumentada[linha * largura + j] -=
                    fator * aumentada[coluna * largura + j];
        }
    }

    Matriz *inversa = matriz_criar(n, n);
    if (!inversa) {
        free(aumentada);
        return NULL;
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inversa->dados[i * n + j] = aumentada[i * largura + (n + j)];

    free(aumentada);
    return inversa;
}
