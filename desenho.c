#include "desenho.h"

static Color cor_etapa(int etapa, int etapa_anterior, float restante, Color verde) {
    Color cor=verde;
    if(etapa>etapa_anterior && restante>0.0f)
        cor.a=(unsigned char)(255.0f*(1.0f-restante/0.25f));
    return cor;
}
static Vector2 ponto_boneco(float x, float y, float escala) {
    return (Vector2){255.0f+x*escala,162.0f+y*escala};
}

void desenhar_forca(int erros, int max, int etapa_anterior, float restante, float escala_boneco, Color roxo, Color verde) {
    int etapa=erros*6/max;
    DrawLineEx((Vector2){95,390},(Vector2){310,390},7,roxo);
    DrawLineEx((Vector2){140,390},(Vector2){140,135},7,roxo);
    DrawLineEx((Vector2){140,135},(Vector2){255,135},7,roxo);
    DrawLineEx((Vector2){255,135},(Vector2){255,162},7,roxo);
    float espessura=5.0f*escala_boneco;
    Vector2 ombros=ponto_boneco(0,63,escala_boneco);
    Vector2 quadril=ponto_boneco(0,120,escala_boneco);
    if(etapa>=1) DrawCircleLinesV(ponto_boneco(0,23,escala_boneco),23*escala_boneco,cor_etapa(1,etapa_anterior,restante,verde));
    if(etapa>=2) DrawLineEx(ponto_boneco(0,46,escala_boneco),quadril,espessura,cor_etapa(2,etapa_anterior,restante,verde));
    if(etapa>=3) DrawLineEx(ombros,ponto_boneco(-35,90,escala_boneco),espessura,cor_etapa(3,etapa_anterior,restante,verde));
    if(etapa>=4) DrawLineEx(ombros,ponto_boneco(35,90,escala_boneco),espessura,cor_etapa(4,etapa_anterior,restante,verde));
    if(etapa>=5) DrawLineEx(quadril,ponto_boneco(-30,163,escala_boneco),espessura,cor_etapa(5,etapa_anterior,restante,verde));
    if(etapa>=6) DrawLineEx(quadril,ponto_boneco(30,163,escala_boneco),espessura,cor_etapa(6,etapa_anterior,restante,verde));
}

