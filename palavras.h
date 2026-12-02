#ifndef PALAVRAS_H
#define PALAVRAS_H
#include <stddef.h>
#define CATEGORIAS_TOTAL 6
const char *categoria_nome(int categoria);
size_t categoria_quantidade(int categoria);
const char *categoria_palavra(int categoria, size_t indice);
size_t categorias_quantidade_total(void);
const char *categorias_palavra_por_indice(size_t indice, int *categoria);
#endif
