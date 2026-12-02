#include "palavras.h"

static const char *const animais[] = {
    "mico leão dourado", "onça pintada", "tartaruga", "borboleta", "tamanduá",
    "capivara", "arara azul", "pinguim", "tucano", "jacaré",
    "anta", "baleia jubarte", "bicho preguiça", "cachorro", "cavalo",
    "coruja", "elefante", "esquilo", "flamingo", "golfinho",
    "girafa", "hipopótamo", "lobo guará", "macaco", "ornitorrinco",
    "papagaio", "polvo", "sapo", "suricata", "zebra"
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
    "banana", "tapioca", "laranja", "brigadeiro", "castanha",
    "abóbora", "acerola", "arroz", "batata doce", "bolo de cenoura",
    "caju", "canjica", "cuscuz", "feijão", "goiaba",
    "jabuticaba", "mandioca", "manga", "maracujá", "milho",
    "morangos", "pamonha", "pastel", "queijo coalho", "uva"
};
static const char *const profissoes[] = {
    "professor", "médica", "enfermeiro", "engenheira", "bombeiro",
    "arquiteta", "jornalista", "veterinária", "eletricista", "dentista",
    "cozinheira", "carpinteiro", "cientista", "padeiro", "fotógrafa",
    "advogado", "motorista", "bibliotecária", "agricultor", "programadora",
    "astronauta", "atriz", "cantor", "costureira", "escritora",
    "farmacêutico", "fisioterapeuta", "geólogo", "mecânica", "piloto"
};
static const char *const esportes[] = {
    "futebol", "voleibol", "basquete", "natação", "atletismo",
    "ginástica", "tênis", "judô", "ciclismo", "handebol",
    "surfe", "esgrima", "remo", "boxe", "patinação",
    "tênis de mesa", "hipismo", "escalada", "beisebol", "canoagem",
    "badminton", "bocha", "caratê", "corrida", "futsal",
    "golfe", "levantamento de peso", "rugby", "skate", "tiro com arco"
};
static const char *const objetos[] = {
    "escova de cabelo", "computador", "bicicleta", "relógio", "geladeira",
    "travesseiro", "tesoura", "lâmpada", "televisão", "mochila",
    "chaveiro", "ventilador", "espelho", "caderno", "escova de dentes",
    "panela", "chaleira", "telefone", "cadeira", "violão",
    "abajur", "almofada", "apontador", "aspirador", "cobertor",
    "colher", "janela", "lanterna", "liquidificador", "microfone"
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
size_t categorias_quantidade_total(void) {
    size_t total=0; int i;
    for(i=0;i<CATEGORIAS_TOTAL;i++) total+=categoria_quantidade(i);
    return total;
}
const char *categorias_palavra_por_indice(size_t indice, int *categoria) {
    int i;
    if(categoria) *categoria=-1;
    for(i=0;i<CATEGORIAS_TOTAL;i++) {
        size_t quantidade=categoria_quantidade(i);
        if(indice<quantidade) {
            if(categoria) *categoria=i;
            return categoria_palavra(i,indice);
        }
        indice-=quantidade;
    }
    return NULL;
}
