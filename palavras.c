#include "palavras.h"
static const char *const nomes[] = {"Animais", "Lugares", "Alimentos"};
static const char *const listas[][10] = {
    {"mico leão dourado", "onça pintada", "tartaruga", "borboleta", "tamanduá", "capivara", "arara azul", "pinguim", "tucano", "jacaré"},
    {"floresta amazônica", "praia", "montanha", "cachoeira", "biblioteca", "museu", "ilha", "deserto", "parque nacional", "rio amazonas"},
    {"açaí", "melancia", "chocolate", "pão de queijo", "abacaxi", "banana", "tapioca", "laranja", "brigadeiro", "castanha"}
};
const char *categoria_nome(int categoria) { return categoria>=0 && categoria<CATEGORIAS_TOTAL ? nomes[categoria] : NULL; }
size_t categoria_quantidade(int categoria) { return categoria_nome(categoria) ? 10u : 0u; }
const char *categoria_palavra(int categoria, size_t indice) { return indice < categoria_quantidade(categoria) ? listas[categoria][indice] : NULL; }

