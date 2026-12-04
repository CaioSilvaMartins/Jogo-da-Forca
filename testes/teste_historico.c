#include "historico.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    HistoricoRegistro r={0}, *lista=NULL; HistoricoEstatisticas e; size_t total; FILE *f;
    assert(argc==2);
    assert(historico_listar(argv[1],&lista,&total) && total==0 && !lista);
    strcpy(r.data,"2026-12-02 14:30:00"); strcpy(r.jogador,"caio"); strcpy(r.adversario,"ste");
    strcpy(r.vencedor,"ste"); r.modo='D'; r.resultado='D'; r.situacao='P'; r.erros_maximos=4; r.pontos=3;
    assert(historico_registrar(argv[1],&r));
    r.modo='S'; r.resultado='D'; r.situacao='N'; r.adversario[0]=0; r.vencedor[0]=0; r.pontos=0;
    assert(historico_registrar(argv[1],&r));
    r.resultado='V'; strcpy(r.vencedor,"caio"); assert(historico_registrar(argv[1],&r));
    r.pontos=3; assert(!historico_registrar(argv[1],&r));
    r.modo='D'; r.resultado='V'; r.situacao='F'; r.pontos=0; strcpy(r.adversario,"ste");
    assert(historico_registrar(argv[1],&r));
    assert(historico_listar(argv[1],&lista,&total) && total==4);
    assert(!strcmp(lista[0].vencedor,"ste") && lista[0].pontos==3);
    assert(lista[1].modo=='S' && lista[1].resultado=='D' && !lista[1].vencedor[0]);
    assert(lista[2].resultado=='V' && !strcmp(lista[2].vencedor,"caio"));
    assert(lista[3].situacao=='F' && lista[3].pontos==0);
    historico_estatisticas(lista,total,"caio",&e);
    assert(e.partidas==4 && e.vitorias==2 && e.derrotas==2 && e.solo==2 && e.dupla==2);
    historico_estatisticas(lista,total,"ste",&e);
    assert(e.partidas==2 && e.vitorias==1 && e.derrotas==1 && e.solo==0 && e.dupla==2);
    historico_estatisticas(lista,total,"outro",&e);
    assert(e.partidas==0 && e.vitorias==0 && e.derrotas==0);
    {
        HistoricoRegistro copia[4];
        memcpy(copia,lista,sizeof copia);
        assert(historico_filtrar_perfil(copia,total,"ste")==2);
        assert(!strcmp(copia[0].vencedor,"ste") && copia[1].situacao=='F');
        memcpy(copia,lista,sizeof copia);
        assert(historico_filtrar_perfil(copia,total,"caio")==4);
        assert(historico_filtrar_perfil(copia,total,"outro")==0);
        assert(historico_filtrar_perfil(NULL,0,"caio")==0);
    }
    free(lista); lista=NULL;
    f=fopen(argv[1],"a"); assert(f); assert(fputs("incompleto",f)>=0); assert(fclose(f)==0);
    assert(!historico_listar(argv[1],&lista,&total));
    assert(!historico_registrar(argv[1],&r));
    return 0;
}
