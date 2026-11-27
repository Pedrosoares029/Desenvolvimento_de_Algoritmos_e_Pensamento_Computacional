#ifndef OPERACOES_H
#define OPERACOES_H

#include "matriz.h"

Matriz *matriz_somar(const Matriz *a, const Matriz *b);
Matriz *matriz_subtrair(const Matriz *a, const Matriz *b);
Matriz *matriz_multiplicar(const Matriz *a, const Matriz *b);
Matriz *matriz_inverter(const Matriz *matriz);

#endif
