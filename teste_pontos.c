#include "jogo.h"
#include "placar.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    FILE *f; int pontos; PlacarEntrada *lista=NULL; size_t total=0;
    assert(argc==2);
    assert(jogo_pontos_por_dificuldade(6)==1);
    assert(jogo_pontos_por_dificuldade(4)==3);
    assert(jogo_pontos_por_dificuldade(3)==7);
    assert(jogo_pontos_por_dificuldade(2)==0);
    f=fopen(argv[1],"wx"); assert(f);
    assert(fputs("caio\nste\ncaio\n",f)>=0); assert(fclose(f)==0);
    assert(placar_ler(argv[1],"caio",&pontos) && pontos==2);
    assert(placar_registrar_pontos(argv[1],"caio",3));
    assert(placar_registrar_pontos(argv[1],"caio",7));
    assert(placar_registrar_pontos(argv[1],"ste",1));
    assert(!placar_registrar_pontos(argv[1],"ste",2));
    assert(placar_ler(argv[1],"caio",&pontos) && pontos==12);
    assert(placar_ler(argv[1],"ste",&pontos) && pontos==2);
    assert(placar_listar(argv[1],&lista,&total) && total==2);
    assert(!strcmp(lista[0].nome,"caio") && lista[0].pontos==12);
    assert(!strcmp(lista[1].nome,"ste") && lista[1].pontos==2);
    free(lista);
    return 0;
}

