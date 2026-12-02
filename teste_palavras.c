#include "palavras.h"
#include "jogo.h"
#include <assert.h>
#include <string.h>

int main(void) {
    int categoria, letra;
    size_t i;
    Jogo jogo;
    static const char *const esperados[] = {
        "Acre", "Alagoas", "Amapá", "Amazonas", "Bahia", "Ceará", "Distrito Federal",
        "Espírito Santo", "Goiás", "Maranhão", "Mato Grosso", "Mato Grosso do Sul",
        "Minas Gerais", "Pará", "Paraíba", "Paraná", "Pernambuco", "Piauí",
        "Rio de Janeiro", "Rio Grande do Norte", "Rio Grande do Sul", "Rondônia",
        "Roraima", "Santa Catarina", "São Paulo", "Sergipe", "Tocantins"
    };
    assert(categoria_quantidade(1)==27);
    assert(categoria_quantidade(3)==20 && categoria_quantidade(4)==20 && categoria_quantidade(5)==20);
    for(i=0;i<27;i++) {
        size_t j, encontrados=0;
        for(j=0;j<categoria_quantidade(1);j++) if(!strcmp(categoria_palavra(1,j),esperados[i])) encontrados++;
        assert(encontrados==1);
    }
    assert(!categoria_nome(-1) && !categoria_nome(CATEGORIAS_TOTAL));
    assert(categoria_quantidade(-1)==0 && !categoria_palavra(-1,0));
    for(categoria=0;categoria<CATEGORIAS_TOTAL;categoria++) {
        assert(categoria_nome(categoria) && categoria_quantidade(categoria)>0);
        assert(!categoria_palavra(categoria,categoria_quantidade(categoria)));
        for(i=0;i<categoria_quantidade(categoria);i++) {
            size_t j;
            for(j=i+1;j<categoria_quantidade(categoria);j++)
                assert(strcmp(categoria_palavra(categoria,i),categoria_palavra(categoria,j)));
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
