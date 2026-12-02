#ifndef PALAVRAS_H
#define PALAVRAS_H
#include <stddef.h>
#define CATEGORIAS_TOTAL 3
const char *categoria_nome(int categoria);
size_t categoria_quantidade(int categoria);
const char *categoria_palavra(int categoria, size_t indice);
#endif

