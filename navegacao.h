#ifndef NAVEGACAO_H
#define NAVEGACAO_H
#include "raylib.h"

/* Prioriza controles alinhados na direcao, depois a distancia. */
static int proximo_foco(const Rectangle *posicoes, int total, int foco, int dx, int dy) {
    Rectangle origem; float x, y, melhor=0; int i, destino=-1, melhor_alinhamento=0;
    if(total<=0 || (!dx && !dy)) return foco;
    if(foco<0 || foco>=total) return 0;
    origem=posicoes[foco]; x=origem.x+origem.width/2; y=origem.y+origem.height/2;
    for(i=0;i<total;i++) {
        Rectangle r=posicoes[i];
        float delta_x=r.x+r.width/2-x, delta_y=r.y+r.height/2-y;
        float principal=dx?delta_x*dx:delta_y*dy;
        float lateral=dx?delta_y:delta_x, custo;
        int alinhado=dx?(r.y<origem.y+origem.height && r.y+r.height>origem.y)
                       :(r.x<origem.x+origem.width && r.x+r.width>origem.x);
        if(principal<=1.0f) continue;
        if(lateral<0) lateral=-lateral;
        custo=principal+2.0f*lateral;
        if(destino<0 || alinhado>melhor_alinhamento || (alinhado==melhor_alinhamento && custo<melhor)) {
            destino=i; melhor=custo; melhor_alinhamento=alinhado;
        }
    }
    return destino>=0?destino:foco;
}
#endif
