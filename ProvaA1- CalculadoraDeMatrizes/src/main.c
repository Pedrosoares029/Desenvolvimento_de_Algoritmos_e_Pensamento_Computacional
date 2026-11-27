#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"
#include "operacoes.h"
#include "utilidades.h"

#define MAX_MATRIZES 10
#define MAX_DIMENSAO 10

static void exibir_menu(void) {
    exibir_cabecalho("MENU DE OPERACOES");
    printf("  1 - Adicao\n");
    printf("  2 - Subtracao\n");
    printf("  3 - Multiplicacao\n");
    printf("  4 - Divisao matricial (A x B^-1 x ...)\n");
    printf("  5 - Exibir matrizes cadastradas\n");
    printf("  0 - Encerrar programa\n");
    printf("----------------------------------------------\n");
}

static void exibir_matrizes(Matriz *matrizes[], int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        printf("\nMatriz %d (%d x %d):\n",
               i + 1, matrizes[i]->linhas, matrizes[i]->colunas);
        matriz_exibir(matrizes[i]);
    }
}

static Matriz *executar_operacao(Matriz *matrizes[], int quantidade,
                                 int opcao) {
    Matriz *resultado = matriz_clonar(matrizes[0]);
    if (!resultado) {
        printf("Nao foi possivel alocar memoria para o resultado.\n");
        return NULL;
    }

    for (int i = 1; i < quantidade; i++) {
        Matriz *proximo = NULL;

        if (opcao == 1) {
            if (resultado->linhas != matrizes[i]->linhas ||
                resultado->colunas != matrizes[i]->colunas) {
                printf("Erro: adicao exige matrizes com dimensoes iguais.\n");
                matriz_liberar(resultado);
                return NULL;
            }
            proximo = matriz_somar(resultado, matrizes[i]);
        } else if (opcao == 2) {
            if (resultado->linhas != matrizes[i]->linhas ||
                resultado->colunas != matrizes[i]->colunas) {
                printf("Erro: subtracao exige matrizes com dimensoes iguais.\n");
                matriz_liberar(resultado);
                return NULL;
            }
            proximo = matriz_subtrair(resultado, matrizes[i]);
        } else if (opcao == 3) {
            if (resultado->colunas != matrizes[i]->linhas) {
                printf("Erro: multiplicacao incompativel na etapa %d.\n", i);
                printf("Colunas do resultado atual: %d; linhas da proxima matriz: %d.\n",
                       resultado->colunas, matrizes[i]->linhas);
                matriz_liberar(resultado);
                return NULL;
            }
            proximo = matriz_multiplicar(resultado, matrizes[i]);
        } else if (opcao == 4) {
            if (matrizes[i]->linhas != matrizes[i]->colunas) {
                printf("Erro: a matriz divisora %d nao e quadrada.\n", i + 1);
                matriz_liberar(resultado);
                return NULL;
            }
            if (resultado->colunas != matrizes[i]->linhas) {
                printf("Erro: dimensoes incompativeis para a divisao na etapa %d.\n", i);
                matriz_liberar(resultado);
                return NULL;
            }

            Matriz *inversa = matriz_inverter(matrizes[i]);
            if (!inversa) {
                printf("Erro: a matriz divisora %d e singular ou nao foi possivel calcular sua inversa.\n",
                       i + 1);
                matriz_liberar(resultado);
                return NULL;
            }

            proximo = matriz_multiplicar(resultado, inversa);
            matriz_liberar(inversa);
        }

        if (!proximo) {
            printf("Nao foi possivel concluir a operacao (memoria insuficiente ou dimensoes invalidas).\n");
            matriz_liberar(resultado);
            return NULL;
        }

        matriz_liberar(resultado);
        resultado = proximo;
    }

    return resultado;
}

int main(void) {
    Matriz *matrizes[MAX_MATRIZES] = {0};
    int quantidade;
    int opcao;

    exibir_cabecalho("CALCULADORA DE MATRIZES");
    printf("Bem-vindo! Cadastre matrizes e realize operacoes matematicas.\n\n");
    printf("  1 - Iniciar cadastro\n");
    printf("  0 - Sair\n");

    int inicio = ler_inteiro("\nEscolha uma opcao: ", 0, 1);
    if (inicio == 0) {
        printf("Programa encerrado. Ate logo!\n");
        return 0;
    }

    quantidade = ler_inteiro("\nQuantidade de matrizes (2 a 10): ",
                             2, MAX_MATRIZES);

    for (int i = 0; i < quantidade; i++) {
        int linhas, colunas;

        printf("\nDefinindo a matriz %d:\n", i + 1);
        linhas = ler_inteiro("Quantidade de linhas (1 a 10): ",
                             1, MAX_DIMENSAO);
        colunas = ler_inteiro("Quantidade de colunas (1 a 10): ",
                              1, MAX_DIMENSAO);

        matrizes[i] = matriz_criar(linhas, colunas);
        if (!matrizes[i]) {
            printf("Erro: nao foi possivel alocar memoria.\n");
            for (int j = 0; j < i; j++) matriz_liberar(matrizes[j]);
            return EXIT_FAILURE;
        }
        matriz_ler(matrizes[i], i + 1);
    }

    do {
        exibir_menu();
        opcao = ler_inteiro("Escolha uma operacao: ", 0, 5);

        if (opcao >= 1 && opcao <= 4) {
            Matriz *resultado = executar_operacao(matrizes, quantidade, opcao);

            if (resultado) {
                printf("\n========== RESULTADO ==========");
                printf("\nDimensoes: %d x %d\n",
                       resultado->linhas, resultado->colunas);
                matriz_exibir(resultado);
                matriz_liberar(resultado);
            }
        } else if (opcao == 5) {
            exibir_matrizes(matrizes, quantidade);
        } else if (opcao == 0) {
            printf("\nEncerrando a calculadora...\n");
        } else {
            printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);

    for (int i = 0; i < quantidade; i++)
        matriz_liberar(matrizes[i]);

    printf("Memoria liberada. Obrigado por utilizar a calculadora!\n");
    return 0;
}
