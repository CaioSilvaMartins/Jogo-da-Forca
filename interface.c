#include "interface.h"
#include "navegacao.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const Color verde={201,250,112,255};
static const Color texto={238,241,250,255}, suave={174,184,202,255};

static Font fonte;
static int fonte_carregada;
static int foco=-1, itens_foco=0, total_foco=0, ativar_foco=0;
static Rectangle posicoes_anteriores[128], posicoes_atuais[128];

void iniciar_foco(void) {
    int sequencia=0, dx=0, dy=0;
    if(IsKeyPressed(KEY_TAB)) sequencia=(IsKeyDown(KEY_LEFT_SHIFT)||IsKeyDown(KEY_RIGHT_SHIFT))?-1:1;
    else if(IsKeyPressed(KEY_RIGHT)) dx=1;
    else if(IsKeyPressed(KEY_LEFT)) dx=-1;
    else if(IsKeyPressed(KEY_DOWN)) dy=1;
    else if(IsKeyPressed(KEY_UP)) dy=-1;
    if(sequencia && total_foco>0) {
        if(foco<0 || foco>=total_foco) foco=sequencia>0?0:total_foco-1;
        else foco=(foco+sequencia+total_foco)%total_foco;
    } else if((dx || dy) && total_foco>0) {
        foco=proximo_foco(posicoes_anteriores,total_foco,foco,dx,dy);
    }
    ativar_foco=IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_KP_ENTER);
    itens_foco=0;
}
static float escala_interface=1.0f, margem_x=0.0f, margem_y=0.0f;

void recortar_interface(int x, int y, int largura, int altura) {
    int esquerda=(int)(margem_x+x*escala_interface);
    int topo=(int)(margem_y+y*escala_interface);
    int direita=(int)(margem_x+(x+largura)*escala_interface);
    int base=(int)(margem_y+(y+altura)*escala_interface);
    BeginScissorMode(esquerda,topo,direita-esquerda,base-topo);
}

Vector2 mouse_interface(void) {
    Vector2 mouse=GetMousePosition();
    return (Vector2){(mouse.x-margem_x)/escala_interface,(mouse.y-margem_y)/escala_interface};
}

/* A fonte vem do sistema; o jogo nao distribui fontes proprietarias. */
void iniciar_fonte(void) {
    int codigos[224], i;
    const char *caminho = NULL;
#ifdef _WIN32
    char windows_fonte[512];
    const char *windows = getenv("WINDIR");
    if (windows && snprintf(windows_fonte, sizeof windows_fonte, "%s/Fonts/segoeui.ttf", windows) > 0 && FileExists(windows_fonte)) caminho = windows_fonte;
#elif defined(__APPLE__)
    if (FileExists("/System/Library/Fonts/Supplemental/Arial.ttf")) caminho = "/System/Library/Fonts/Supplemental/Arial.ttf";
#else
    if (FileExists("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) caminho = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
    else if (FileExists("/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf")) caminho = "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf";
#endif
    fonte=GetFontDefault();
    for (i=0; i<224; i++) codigos[i]=i+32;
    if(caminho) {
        Font carregada=LoadFontEx(caminho,48,codigos,224);
        if(IsFontValid(carregada)) {
            fonte=carregada; fonte_carregada=1;
            SetTextureFilter(fonte.texture,TEXTURE_FILTER_BILINEAR);
        }
    }
}
void texto_ui(const char *s, int x, int y, int tamanho, Color cor) {
    DrawTextEx(fonte,s,(Vector2){(float)x,(float)y},(float)tamanho,0.35f,cor);
}
int medir_ui(const char *s, int tamanho) {
    return (int)MeasureTextEx(fonte,s,(float)tamanho,0.35f).x;
}
#define DrawText texto_ui
#define MeasureText medir_ui

int botao_com_foco(Rectangle r, const char *s, Color cor, Color tinta, Color cor_foco) {
    int hover = CheckCollisionPointRec(mouse_interface(), r);
    int indice=itens_foco++;
    if(indice<128) posicoes_atuais[indice]=r;
    int clicado=hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    if(clicado) foco=indice;
    DrawRectangleRounded(r, .23f, 8, hover ? ColorBrightness(cor, .12f) : cor);
    if(foco==indice) DrawRectangleRoundedLinesEx(r,.23f,8,3,cor_foco);
    DrawText(s, (int)(r.x + (r.width - MeasureText(s, 19))/2), (int)(r.y + (r.height - 19)/2), 19, tinta);
    return clicado || (foco==indice && ativar_foco);
}

int botao(Rectangle r, const char *s, Color cor, Color tinta) {
    Color destaque=(cor.r==verde.r && cor.g==verde.g && cor.b==verde.b && cor.a==verde.a)
        ?(Color){104,65,180,255}:verde;
    return botao_com_foco(r,s,cor,tinta,destaque);
}

void desenhar_feedback(const char *mensagem, Color cor, float restante) {
    float visibilidade=1.0f;
    if(restante>2.25f) visibilidade=(2.5f-restante)/0.25f;
    else if(restante<0.25f) visibilidade=restante/0.25f;
    if(visibilidade<0.0f) visibilidade=0.0f;
    if(visibilidade>1.0f) visibilidade=1.0f;
    cor.a=(unsigned char)(255.0f*visibilidade);
    DrawText(mensagem,390,532+(int)(10.0f*(1.0f-visibilidade)),18,cor);
}

int campo(Rectangle r, const char *titulo, const char *valor, int ativo, int secreto) {
    int indice=itens_foco++;
    if(indice<128) posicoes_atuais[indice]=r;
    if(CheckCollisionPointRec(mouse_interface(),r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) foco=indice;
    if(foco==indice) ativo=1;
    DrawText(titulo, (int)r.x, (int)r.y - 24, 17, suave);
    DrawRectangleRounded(r, .18f, 6, (Color){27,30,44,255});
    DrawRectangleRoundedLinesEx(r, .18f, 6, 2, ativo ? verde : (Color){75,79,98,255});
    if (secreto) valor = "Digitação oculta";
    recortar_interface((int)r.x + 9, (int)r.y, (int)r.width - 18, (int)r.height);
    DrawText(valor, (int)r.x + 12, (int)r.y + 14, 20, texto);
    EndScissorMode();
    return foco==indice;
}


void interface_transformar(float escala,float x,float y) { escala_interface=escala; margem_x=x; margem_y=y; }
void interface_finalizar_foco(int mudou) { if(mudou) { foco=-1; total_foco=0; } else { total_foco=itens_foco<128?itens_foco:128; memcpy(posicoes_anteriores,posicoes_atuais,(size_t)total_foco*sizeof *posicoes_atuais); } }
Font interface_fonte(void) { return fonte; }
void interface_encerrar(void) { if(fonte_carregada) UnloadFont(fonte); }
