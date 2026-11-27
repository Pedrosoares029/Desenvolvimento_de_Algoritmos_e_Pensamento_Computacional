#ifndef MATRIZ_H
#define MATRIZ_H

typedef struct {
    int linhas;
    int colunas;
    double *dados;
} Matriz;

Matriz *matriz_criar(int linhas, int colunas);
Matriz *matriz_clonar(const Matriz *origem);
void matriz_liberar(Matriz *matriz);
int matriz_ler(Matriz *matriz, int numero);
void matriz_exibir(const Matriz *matriz);

#endif
