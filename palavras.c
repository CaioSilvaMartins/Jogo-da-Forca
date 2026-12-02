#include "palavras.h"

static const char *const animais[] = {
    "mico leão dourado", "onça pintada", "tartaruga", "borboleta", "tamanduá",
    "capivara", "arara azul", "pinguim", "tucano", "jacaré"
};
static const char *const estados[] = {
    "Acre", "Alagoas", "Amapá", "Amazonas", "Bahia", "Ceará", "Distrito Federal",
    "Espírito Santo", "Goiás", "Maranhão", "Mato Grosso", "Mato Grosso do Sul",
    "Minas Gerais", "Pará", "Paraíba", "Paraná", "Pernambuco", "Piauí",
    "Rio de Janeiro", "Rio Grande do Norte", "Rio Grande do Sul", "Rondônia",
    "Roraima", "Santa Catarina", "São Paulo", "Sergipe", "Tocantins"
};
static const char *const alimentos[] = {
    "açaí", "melancia", "chocolate", "pão de queijo", "abacaxi",
    "banana", "tapioca", "laranja", "brigadeiro", "castanha"
};
typedef struct { const char *nome; const char *const *palavras; size_t quantidade; } Categoria;
#define QUANTIDADE(a) (sizeof(a)/sizeof((a)[0]))
static const Categoria categorias[] = {
    {"Animais", animais, QUANTIDADE(animais)},
    {"Estados e DF", estados, QUANTIDADE(estados)},
    {"Alimentos", alimentos, QUANTIDADE(alimentos)}
};
const char *categoria_nome(int categoria) { return categoria>=0 && categoria<CATEGORIAS_TOTAL ? categorias[categoria].nome : NULL; }
size_t categoria_quantidade(int categoria) { return categoria_nome(categoria) ? categorias[categoria].quantidade : 0u; }
const char *categoria_palavra(int categoria, size_t indice) { return indice < categoria_quantidade(categoria) ? categorias[categoria].palavras[indice] : NULL; }

