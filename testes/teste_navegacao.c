#include "navegacao.h"
#include <assert.h>

int main(void) {
    Rectangle historico[]={{60,510,180,44},{260,510,180,44},{60,570,200,48}};
    Rectangle perfis[]={{60,145,380,52},{470,145,380,52},{60,217,380,52},{470,217,380,52}};
    Rectangle categorias[]={{80,245,230,48},{80,300,230,48},{325,300,230,48},{570,300,230,48},{80,355,230,48},{325,355,230,48},{570,355,230,48}};
    assert(proximo_foco(historico,3,0,1,0)==1);
    assert(proximo_foco(historico,3,1,-1,0)==0);
    assert(proximo_foco(historico,3,0,0,1)==2);
    assert(proximo_foco(historico,3,2,0,-1)==0);
    assert(proximo_foco(perfis,4,0,0,1)==2);
    assert(proximo_foco(perfis,4,2,1,0)==3);
    assert(proximo_foco(categorias,7,1,0,1)==4);
    assert(proximo_foco(categorias,7,4,1,0)==5);
    assert(proximo_foco(categorias,7,5,0,-1)==2);
    assert(proximo_foco(categorias,7,0,0,-1)==0);
    return 0;
}
