#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <float.h>
#include <math.h>
#include <ctype.h>
#include "utilidades.h"


int ler_inteiro(const char *mensagem, int minimo, int maximo) {
    char linha[128];
    char *fim;
    long valor;

    for (;;) {
        printf("%s", mensagem);
        if (!fgets(linha, sizeof(linha), stdin)) {
            printf("\nEntrada encerrada. Finalizando.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        valor = strtol(linha, &fim, 10);
        while (isspace((unsigned char)*fim)) fim++;

        if (fim == linha || *fim != '\0' || errno == ERANGE ||
            valor < minimo || valor > maximo) {
            printf("Entrada invalida. Informe um numero inteiro entre %d e %d.\n",
                   minimo, maximo);
            continue;
        }
        return (int)valor;
    }
}

double ler_decimal(const char *mensagem) {
    char linha[128];
    char *fim;
    double valor;

    for (;;) {
        printf("%s", mensagem);
        if (!fgets(linha, sizeof(linha), stdin)) {
            printf("\nEntrada encerrada. Finalizando.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        valor = strtod(linha, &fim);
        while (isspace((unsigned char)*fim)) fim++;

        if (fim == linha || *fim != '\0' || errno == ERANGE || !isfinite(valor) ||
            valor > DBL_MAX || valor < -DBL_MAX) {
            printf("Valor invalido. Digite um numero, por exemplo 3 ou 2.5.\n");
            continue;
        }
        return valor;
    }
}

void limpar_tela_logica(void) {
    printf("\n");
}

void exibir_cabecalho(const char *titulo) {
    printf("\n==============================================\n");
    printf("       %s\n", titulo);
    printf("==============================================\n");
}
