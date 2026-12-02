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
static const char *const profissoes[] = {
    "professor", "médica", "enfermeiro", "engenheira", "bombeiro",
    "arquiteta", "jornalista", "veterinária", "eletricista", "dentista",
    "cozinheira", "carpinteiro", "cientista", "padeiro", "fotógrafa",
    "advogado", "motorista", "bibliotecária", "agricultor", "programadora"
};
static const char *const esportes[] = {
    "futebol", "voleibol", "basquete", "natação", "atletismo",
    "ginástica", "tênis", "judô", "ciclismo", "handebol",
    "surfe", "esgrima", "remo", "boxe", "patinação",
    "tênis de mesa", "hipismo", "escalada", "beisebol", "canoagem"
};
static const char *const objetos[] = {
    "escova de cabelo", "computador", "bicicleta", "relógio", "geladeira",
    "travesseiro", "tesoura", "lâmpada", "televisão", "mochila",
    "chaveiro", "ventilador", "espelho", "caderno", "escova de dentes",
    "panela", "chaleira", "telefone", "cadeira", "violão"
};
typedef struct { const char *nome; const char *const *palavras; size_t quantidade; } Categoria;
#define QUANTIDADE(a) (sizeof(a)/sizeof((a)[0]))
static const Categoria categorias[] = {
    {"Animais", animais, QUANTIDADE(animais)},
    {"Estados e DF", estados, QUANTIDADE(estados)},
    {"Alimentos", alimentos, QUANTIDADE(alimentos)},
    {"Profissoes", profissoes, QUANTIDADE(profissoes)},
    {"Esportes", esportes, QUANTIDADE(esportes)},
    {"Objetos", objetos, QUANTIDADE(objetos)}
};
const char *categoria_nome(int categoria) { return categoria>=0 && categoria<CATEGORIAS_TOTAL ? categorias[categoria].nome : NULL; }
size_t categoria_quantidade(int categoria) { return categoria_nome(categoria) ? categorias[categoria].quantidade : 0u; }
const char *categoria_palavra(int categoria, size_t indice) { return indice < categoria_quantidade(categoria) ? categorias[categoria].palavras[indice] : NULL; }
