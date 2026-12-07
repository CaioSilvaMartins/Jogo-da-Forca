#include "sorteio.h"
#include "palavras.h"
#include <stdlib.h>
#include <string.h>

/* Rejeita valores excedentes para manter a mesma chance para cada indice. */
static size_t indice_sorteado(size_t quantidade) {
    unsigned long alcance=(unsigned long)RAND_MAX+1UL, limite, valor;
    if(!quantidade || quantidade>alcance) return quantidade;
    limite=alcance-(alcance%(unsigned long)quantidade);
    do { valor=(unsigned long)rand(); } while(valor>=limite);
    return (size_t)(valor%(unsigned long)quantidade);
}

static const char *palavra_da_selecao(int categoria, size_t indice, int *categoria_sorteada) {
    if(categoria==CATEGORIAS_TOTAL) return categorias_palavra_por_indice(indice,categoria_sorteada);
    if(categoria_sorteada) *categoria_sorteada=categoria;
    return categoria_palavra(categoria,indice);
}

const char *sortear_palavra(int categoria, const char *anterior, int *categoria_sorteada) {
    size_t total=categoria==CATEGORIAS_TOTAL?categorias_quantidade_total():categoria_quantidade(categoria);
    size_t i, elegiveis=0, escolhida;
    for(i=0;i<total;i++) {
        const char *palavra=palavra_da_selecao(categoria,i,NULL);
        if(palavra && (!anterior[0] || strcmp(palavra,anterior))) elegiveis++;
    }
    if(!elegiveis) return palavra_da_selecao(categoria,indice_sorteado(total),categoria_sorteada);
    escolhida=indice_sorteado(elegiveis);
    for(i=0;i<total;i++) {
        const char *palavra=palavra_da_selecao(categoria,i,NULL);
        if(palavra && (!anterior[0] || strcmp(palavra,anterior))) {
            if(escolhida==0) return palavra_da_selecao(categoria,i,categoria_sorteada);
            escolhida--;
        }
    }
    return NULL;
}

