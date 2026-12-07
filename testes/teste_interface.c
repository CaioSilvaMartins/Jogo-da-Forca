#include "interface.h"
#include <assert.h>
#include <string.h>
static int tecla, clique;
static Vector2 mouse;
bool IsKeyPressed(int k) { return k==tecla; }
bool IsKeyDown(int k) { (void)k; return false; }
bool IsMouseButtonPressed(int b) { (void)b; return clique!=0; }
Vector2 GetMousePosition(void) { return mouse; }
bool CheckCollisionPointRec(Vector2 p, Rectangle r) { return p.x>=r.x && p.x<=r.x+r.width && p.y>=r.y && p.y<=r.y+r.height; }
void DrawRectangleRounded(Rectangle r,float roundness,int segments,Color color) { (void)r;(void)roundness;(void)segments;(void)color; }
void DrawRectangleRoundedLinesEx(Rectangle r,float roundness,int segments,float thick,Color color) { (void)r;(void)roundness;(void)segments;(void)thick;(void)color; }
Color ColorBrightness(Color c,float factor) { (void)factor; return c; }
void DrawTextEx(Font f,const char *s,Vector2 p,float size,float spacing,Color color) { (void)f;(void)s;(void)p;(void)size;(void)spacing;(void)color; }
Vector2 MeasureTextEx(Font f,const char *s,float size,float spacing) { (void)f;(void)size;(void)spacing; return (Vector2){(float)strlen(s)*8,20}; }
void BeginScissorMode(int x,int y,int w,int h) { (void)x;(void)y;(void)w;(void)h; }
void EndScissorMode(void) {}
bool FileExists(const char *p) { (void)p; return false; }
Font GetFontDefault(void) { Font f={0}; return f; }
Font LoadFontEx(const char *p,int s,const int *c,int n) { Font f={0};(void)p;(void)s;(void)c;(void)n;return f; }
bool IsFontValid(Font f) { (void)f; return false; }
void SetTextureFilter(Texture2D t,int f) { (void)t;(void)f; }
void UnloadFont(Font f) { (void)f; }
int main(void) {
    Rectangle a={0,0,40,40}, b={50,0,40,40}, c={0,50,40,40};
    Color cor={0,0,0,255};
    interface_transformar(2,100,20); iniciar_fonte();
    iniciar_foco(); botao(a,"A",cor,cor); botao(b,"B",cor,cor); botao(c,"C",cor,cor); interface_finalizar_foco(0);
    tecla=KEY_TAB; iniciar_foco(); assert(!botao(a,"A",cor,cor)); botao(b,"B",cor,cor); botao(c,"C",cor,cor); interface_finalizar_foco(0);
    tecla=KEY_DOWN; iniciar_foco(); botao(a,"A",cor,cor); botao(b,"B",cor,cor); botao(c,"C",cor,cor); interface_finalizar_foco(0);
    tecla=KEY_ENTER; iniciar_foco(); assert(!botao(a,"A",cor,cor)); assert(!botao(b,"B",cor,cor)); assert(botao(c,"C",cor,cor)); interface_finalizar_foco(0);
    tecla=0; clique=1; mouse=(Vector2){220,40}; iniciar_foco(); assert(!botao(a,"A",cor,cor)); assert(botao(b,"B",cor,cor)); botao(c,"C",cor,cor);
    interface_encerrar(); return 0;
}
