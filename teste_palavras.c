#include "palavras.h"
#include "jogo.h"
#include <assert.h>

int main(void) {
    int categoria, letra;
    size_t i;
    Jogo jogo;
    assert(!categoria_nome(-1) && !categoria_nome(CATEGORIAS_TOTAL));
    assert(categoria_quantidade(-1)==0 && !categoria_palavra(-1,0));
    for(categoria=0;categoria<CATEGORIAS_TOTAL;categoria++) {
        assert(categoria_nome(categoria) && categoria_quantidade(categoria)>0);
        assert(!categoria_palavra(categoria,categoria_quantidade(categoria)));
        for(i=0;i<categoria_quantidade(categoria);i++) {
            assert(jogo_iniciar(&jogo,categoria_palavra(categoria,i),6));
            for(letra='a';letra<='z' && jogo_estado(&jogo)==EM_ANDAMENTO;letra++) {
                if(jogo.tentadas[letra-'a']==0 && jogo.erros<5) {
                    /* So acertar letras presentes permite validar toda a palavra. */
                    const char *p=jogo.bases;
                    while(*p && *p!=letra) p++;
                    if(*p) assert(jogo_tentar(&jogo,(char)letra)==ACERTOU);
                }
            }
            assert(jogo_estado(&jogo)==VITORIA);
        }
    }
    return 0;
}

