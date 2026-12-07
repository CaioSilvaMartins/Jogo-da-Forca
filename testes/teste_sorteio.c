#include "sorteio.h"
#include "palavras.h"
#include "jogo.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    char anterior[TAM_PALAVRA]="padeiro"; int i, tema;
    srand(123);
    for(i=0;i<1000;i++) {
        const char *palavra=sortear_palavra(3,anterior,&tema);
        assert(palavra && tema==3 && strcmp(palavra,anterior));
        strcpy(anterior,palavra);
    }
    for(i=0;i<1000;i++) {
        const char *palavra=sortear_palavra(CATEGORIAS_TOTAL,anterior,&tema);
        assert(palavra && tema>=0 && tema<CATEGORIAS_TOTAL && strcmp(palavra,anterior));
        strcpy(anterior,palavra);
    }
    assert(!sortear_palavra(-1,anterior,&tema));
    return 0;
}
