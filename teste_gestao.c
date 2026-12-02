#include "perfis.h"
#include "placar.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    Perfis p={0}, recarregado={0}; Apelidos a={0}, salvos={0}; int pontos;
    FILE *f;
    assert(argc==4);
    assert(perfis_carregar(&p,argv[1]));
    assert(apelidos_carregar(&a,argv[2]));
    assert(perfis_adicionar(&p,argv[1],"caio")==PERFIL_OK);
    assert(perfis_adicionar(&p,argv[1],"ste")==PERFIL_OK);
    assert(placar_registrar(argv[3],"caio"));
    assert(placar_registrar(argv[3],"caio"));
    assert(placar_registrar(argv[3],"ste"));
    assert(apelidos_renomear(&p,&a,argv[2],argv[3],"caio","ste")==PERFIL_DUPLICADO);
    assert(apelidos_renomear(&p,&a,argv[2],argv[3],"caio","Carlos")==PERFIL_OK);
    assert(!strcmp(apelidos_nome(&a,"caio"),"Carlos"));
    assert(apelidos_carregar(&salvos,argv[2]));
    assert(!strcmp(apelidos_nome(&salvos,"caio"),"Carlos"));
    assert(placar_ler(argv[3],"caio",&pontos) && pontos==2);
    assert(!apelidos_disponivel(&p,&a,"","carlos"));
    assert(perfis_remover(&p,argv[1],"ste")==PERFIL_OK);
    assert(perfis_carregar(&recarregado,argv[1]) && recarregado.total==1);
    assert(placar_ler(argv[3],"ste",&pontos) && pontos==1);
    assert(apelidos_renomear(&p,&a,argv[2],argv[3],"caio","ste")==PERFIL_DUPLICADO);
    f=fopen(argv[2],"a"); assert(f); assert(fputs("incompleto",f)>=0); assert(fclose(f)==0);
    assert(!apelidos_carregar(&salvos,argv[2]));
    assert(apelidos_renomear(&p,&a,argv[2],argv[3],"caio","outro")==PERFIL_ERRO);
    assert(placar_ler(argv[3],"caio",&pontos) && pontos==2);
    return 0;
}

