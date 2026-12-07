#include "raylib.h"
#include "jogo.h"
#include "placar.h"
#include "perfis.h"
#include "palavras.h"
#include "historico.h"
#include "navegacao.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
__declspec(dllimport) int __stdcall IsZoomed(void *janela);
#endif

static int janela_ampliada(void) {
#ifdef _WIN32
    if(IsZoomed(GetWindowHandle())) return 1;
#endif
    return IsWindowMaximized() || IsWindowFullscreen() || IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
}

typedef enum { MENU, MODO, PREPARAR, CONFIGURAR, SOLO, SEGREDO, JOGAR, RESULTADO, RANKING, HISTORICO, PERFIS, SELECIONAR, NOVO_PERFIL, GERIR_PERFIL, ESTATISTICAS, RENOMEAR_PERFIL, CONFIRMAR_EXCLUSAO } Tela;
static const Color fundo = {21, 27, 44, 255}, painel = {36, 43, 65, 255};
static const Color roxo = {147, 157, 205, 255}, verde = {201, 250, 112, 255};
static const Color texto = {238, 241, 250, 255}, suave = {174, 184, 202, 255};
static const char *arquivo = "placar-forca.txt";
static Font fonte;
static int fonte_carregada;
enum { SOM_ACERTO, SOM_ERRO, SOM_VITORIA, SOM_DERROTA, SONS_TOTAL };
static Sound sons[SONS_TOTAL];
static int audio_pronto=0, sons_disponiveis=0, sons_ativos=1;

static Sound criar_som(float inicio, float fim, float duracao) {
    const unsigned int taxa=22050;
    unsigned int total=(unsigned int)(taxa*duracao), i;
    short *amostras=malloc(total*sizeof *amostras);
    Sound som={0}; Wave onda={0}; float fase=0.0f;
    if(!amostras) return som;
    for(i=0;i<total;i++) {
        float progresso=(float)i/(float)total;
        float envelope=fminf(1.0f,progresso/0.06f)*fminf(1.0f,(1.0f-progresso)/0.25f);
        float frequencia=inicio+(fim-inicio)*progresso;
        fase+=6.28318530718f*frequencia/(float)taxa;
        amostras[i]=(short)(sinf(fase)*envelope*7000.0f);
    }
    onda.frameCount=total; onda.sampleRate=taxa; onda.sampleSize=16; onda.channels=1; onda.data=amostras;
    som=LoadSoundFromWave(onda); free(amostras);
    return som;
}
static void iniciar_sons(void) {
    int i;
    InitAudioDevice();
    if(!IsAudioDeviceReady()) return;
    audio_pronto=1;
    sons[SOM_ACERTO]=criar_som(520,700,0.14f);
    sons[SOM_ERRO]=criar_som(310,190,0.18f);
    sons[SOM_VITORIA]=criar_som(460,920,0.38f);
    sons[SOM_DERROTA]=criar_som(380,140,0.38f);
    sons_disponiveis=1;
    for(i=0;i<SONS_TOTAL;i++) if(!IsSoundValid(sons[i])) { sons_disponiveis=0; sons_ativos=0; break; }
}
static void tocar_som(int indice) {
    if(audio_pronto && sons_ativos && IsSoundValid(sons[indice])) PlaySound(sons[indice]);
}
static void encerrar_sons(void) {
    int i;
    if(!audio_pronto) return;
    for(i=0;i<SONS_TOTAL;i++) if(IsSoundValid(sons[i])) UnloadSound(sons[i]);
    CloseAudioDevice();
}
static int foco=-1, itens_foco=0, total_foco=0, ativar_foco=0;
static Rectangle posicoes_anteriores[128], posicoes_atuais[128];

static void iniciar_foco(void) {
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

static void recortar_interface(int x, int y, int largura, int altura) {
    int esquerda=(int)(margem_x+x*escala_interface);
    int topo=(int)(margem_y+y*escala_interface);
    int direita=(int)(margem_x+(x+largura)*escala_interface);
    int base=(int)(margem_y+(y+altura)*escala_interface);
    BeginScissorMode(esquerda,topo,direita-esquerda,base-topo);
}

static Vector2 mouse_interface(void) {
    Vector2 mouse=GetMousePosition();
    return (Vector2){(mouse.x-margem_x)/escala_interface,(mouse.y-margem_y)/escala_interface};
}

/* Rejeita valores excedentes para manter a mesma chance para cada indice. */
static size_t indice_sorteado(size_t quantidade) {
    unsigned long alcance=(unsigned long)RAND_MAX+1UL, limite, valor;
    if(!quantidade || quantidade>alcance) return quantidade;
    limite=alcance-(alcance%(unsigned long)quantidade);
    do { valor=(unsigned long)rand(); } while(valor>=limite);
    return (size_t)(valor%(unsigned long)quantidade);
}

static const char *palavra_da_selecao(int categoria, size_t indice, int *categoria_sorteada) {
    if(categoria==CATEGORIAS_TOTAL) return categorias_palavra_por_indice(indice,categoria_sorteada);
    if(categoria_sorteada) *categoria_sorteada=categoria;
    return categoria_palavra(categoria,indice);
}

static const char *sortear_palavra(int categoria, const char *anterior, int *categoria_sorteada) {
    size_t total=categoria==CATEGORIAS_TOTAL?categorias_quantidade_total():categoria_quantidade(categoria);
    size_t i, elegiveis=0, escolhida;
    for(i=0;i<total;i++) {
        const char *palavra=palavra_da_selecao(categoria,i,NULL);
        if(palavra && (!anterior[0] || strcmp(palavra,anterior))) elegiveis++;
    }
    if(!elegiveis) return palavra_da_selecao(categoria,indice_sorteado(total),categoria_sorteada);
    escolhida=indice_sorteado(elegiveis);
    for(i=0;i<total;i++) {
        const char *palavra=palavra_da_selecao(categoria,i,NULL);
        if(palavra && (!anterior[0] || strcmp(palavra,anterior))) {
            if(escolhida==0) return palavra_da_selecao(categoria,i,categoria_sorteada);
            escolhida--;
        }
    }
    return NULL;
}

/* A fonte vem do sistema; o jogo nao distribui fontes proprietarias. */
static void iniciar_fonte(void) {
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
static void texto_ui(const char *s, int x, int y, int tamanho, Color cor) {
    DrawTextEx(fonte,s,(Vector2){(float)x,(float)y},(float)tamanho,0.35f,cor);
}
static int medir_ui(const char *s, int tamanho) {
    return (int)MeasureTextEx(fonte,s,(float)tamanho,0.35f).x;
}
#define DrawText texto_ui
#define MeasureText medir_ui

static int botao_com_foco(Rectangle r, const char *s, Color cor, Color tinta, Color cor_foco) {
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

static int botao(Rectangle r, const char *s, Color cor, Color tinta) {
    Color destaque=(cor.r==verde.r && cor.g==verde.g && cor.b==verde.b && cor.a==verde.a)
        ?(Color){104,65,180,255}:verde;
    return botao_com_foco(r,s,cor,tinta,destaque);
}

static void desenhar_feedback(const char *mensagem, Color cor, float restante) {
    float visibilidade=1.0f;
    if(restante>2.25f) visibilidade=(2.5f-restante)/0.25f;
    else if(restante<0.25f) visibilidade=restante/0.25f;
    if(visibilidade<0.0f) visibilidade=0.0f;
    if(visibilidade>1.0f) visibilidade=1.0f;
    cor.a=(unsigned char)(255.0f*visibilidade);
    DrawText(mensagem,390,532+(int)(10.0f*(1.0f-visibilidade)),18,cor);
}

static int campo(Rectangle r, const char *titulo, const char *valor, int ativo, int secreto) {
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

static void inserir(char *s, size_t cap, int cp, int max_caracteres) {
    int bytes, count = 0; size_t n = strlen(s), i;
    const char *utf8;
    if (cp < 32 || cp == 127) return;
    for (i = 0; i < n; i++) if (((unsigned char)s[i] & 0xc0) != 0x80) count++;
    utf8 = CodepointToUTF8(cp, &bytes);
    if (count < max_caracteres && n + (size_t)bytes < cap) { memcpy(s+n, utf8, (size_t)bytes); s[n+bytes] = 0; }
}
static void apagar(char *s) {
    size_t n = strlen(s); if (!n) return;
    do { n--; } while (n && ((unsigned char)s[n] & 0xc0) == 0x80);
    s[n] = 0;
}

static void ranking(const Apelidos *apelidos) {
    PlacarEntrada *lista=NULL; size_t total=0, i;
    DrawText("Ranking de pontos - 10 primeiros", 58, 90, 30, texto);
    if (!placar_listar(arquivo,&lista,&total)) { DrawText("Não foi possível ler o placar.", 60, 155, 20, suave); return; }
    if (!total) DrawText("Nenhum ponto registrado ainda.", 60, 155, 20, suave);
    else { for(i=0;i<total && i<10;i++) DrawText(TextFormat("%i.  %s   -   %i ponto(s)",(int)i+1,apelidos_nome(apelidos,lista[i].nome),lista[i].pontos), 65, 150+(int)i*32, 21, texto); }
    free(lista);
}

static Color cor_etapa(int etapa, int etapa_anterior, float restante) {
    Color cor=verde;
    if(etapa>etapa_anterior && restante>0.0f)
        cor.a=(unsigned char)(255.0f*(1.0f-restante/0.25f));
    return cor;
}
static Vector2 ponto_boneco(float x, float y, float escala) {
    return (Vector2){255.0f+x*escala,162.0f+y*escala};
}

static void forca(int erros, int max, int etapa_anterior, float restante, float escala_boneco) {
    int etapa=erros*6/max;
    DrawLineEx((Vector2){95,390},(Vector2){310,390},7,roxo);
    DrawLineEx((Vector2){140,390},(Vector2){140,135},7,roxo);
    DrawLineEx((Vector2){140,135},(Vector2){255,135},7,roxo);
    DrawLineEx((Vector2){255,135},(Vector2){255,162},7,roxo);
    float espessura=5.0f*escala_boneco;
    Vector2 ombros=ponto_boneco(0,63,escala_boneco);
    Vector2 quadril=ponto_boneco(0,120,escala_boneco);
    if(etapa>=1) DrawCircleLinesV(ponto_boneco(0,23,escala_boneco),23*escala_boneco,cor_etapa(1,etapa_anterior,restante));
    if(etapa>=2) DrawLineEx(ponto_boneco(0,46,escala_boneco),quadril,espessura,cor_etapa(2,etapa_anterior,restante));
    if(etapa>=3) DrawLineEx(ombros,ponto_boneco(-35,90,escala_boneco),espessura,cor_etapa(3,etapa_anterior,restante));
    if(etapa>=4) DrawLineEx(ombros,ponto_boneco(35,90,escala_boneco),espessura,cor_etapa(4,etapa_anterior,restante));
    if(etapa>=5) DrawLineEx(quadril,ponto_boneco(-30,163,escala_boneco),espessura,cor_etapa(5,etapa_anterior,restante));
    if(etapa>=6) DrawLineEx(quadril,ponto_boneco(30,163,escala_boneco),espessura,cor_etapa(6,etapa_anterior,restante));
}

static void desenhar_palavra(const Jogo *jogo, const char *mostrar, char ultima_letra, float restante) {
    size_t p=0, pos=0;
    recortar_interface(385,230,530,105);
    while(mostrar[p] && pos<MAX_LETRAS) {
        char letra[5]={0}; unsigned char c=(unsigned char)mostrar[p];
        size_t n=c<0x80?1:c<0xe0?2:c<0xf0?3:4;
        Color cor=texto; float deslocamento=0.0f;
        size_t j;
        for(j=0;j<n && mostrar[p];j++) letra[j]=mostrar[p++];
        if(restante>0.0f && jogo->bases[pos]==ultima_letra) {
            float t=restante/0.25f;
            cor.r=(unsigned char)(texto.r+(verde.r-texto.r)*t);
            cor.g=(unsigned char)(texto.g+(verde.g-texto.g)*t);
            cor.b=(unsigned char)(texto.b+(verde.b-texto.b)*t);
            deslocamento=4.0f*t;
        }
        {
            float x=390.0f+(float)(pos%22)*23.0f;
            float y=238.0f+(float)(pos/22)*24.0f;
            float largura=MeasureTextEx(fonte,letra,20,1).x;
            DrawTextEx(fonte,letra,(Vector2){x+(23.0f-largura)/2.0f,y+deslocamento},20,1,cor);
        }
        pos++;
    }
    EndScissorMode();
}

int main(void) {
    Tela tela=MENU, origem_perfil=PERFIS; Jogo jogo; int campo_ativo=0, adiv=-1, limite=0, pontos[2]={0,0}, salvo=1;
    char nomes[2][10]={{0}}, tema[30]={0}, segredo[TAM_PALAVRA]={0}, mensagem[160]={0};
    char nome_novo[PERFIL_NOME]={0}, perfil_editado[PERFIL_NOME]={0}, palavra_anterior[TAM_PALAVRA]={0}; Perfis perfis={0}; Apelidos apelidos={0};
    const char *arquivo_perfis="perfis-forca.txt";
    const char *arquivo_apelidos="apelidos-forca.txt";
    int perfis_ok=perfis_carregar(&perfis,arquivo_perfis), selecao_jogador=0, pagina=0;
    int apelidos_ok=apelidos_carregar(&apelidos,arquivo_apelidos);
    int modo_solo=0, categoria=-1, mostrar_segredo=0;
    int historico_ok=1, historico_salvo=1;
    HistoricoRegistro *historico=NULL;
    size_t historico_total=0, historico_pagina=0;
    int historico_por_perfil=0;
    HistoricoEstatisticas estatisticas={0};
    int estatisticas_ok=1, pontos_perfil=0, pontos_perfil_ok=1;
    float transicao_restante=0.0f;
    float animacao_letra=0.0f, animacao_boneco=0.0f;
    int etapa_anterior=0; char ultima_letra=0;
    char feedback[100]={0}; float tempo_feedback=0.0f;
    Color cor_feedback=suave;
    char *campos[]={tema,segredo};
    const size_t caps[]={sizeof tema,sizeof segredo};
    const int limites[]={29,60};
    int i;
    srand((unsigned int)time(NULL));
    SetConfigFlags(FLAG_VSYNC_HINT|FLAG_WINDOW_RESIZABLE|FLAG_MSAA_4X_HINT|FLAG_WINDOW_HIGHDPI);
    InitWindow(960, 680, "Jogo da Força");
    SetWindowMinSize(480,340);
    iniciar_fonte(); iniciar_sons(); SetTargetFPS(60);
    while(!WindowShouldClose()) {
        Tela tela_desenhada=tela;
        int click=IsMouseButtonPressed(MOUSE_BUTTON_LEFT), cp;
        const float margem_menu=70.0f;
        const float largura_painel=390.0f*0.85f;
        const float altura_painel=440.0f*0.85f;
        Rectangle painel_menu={
            960.0f-margem_menu-largura_painel,325.0f-altura_painel/2.0f,
            largura_painel,altura_painel
        };
        int menu_ampliado=tela==MENU && janela_ampliada();
        int ajuste_y=menu_ampliado?35:0;
        float escala_x=(float)GetScreenWidth()/960.0f, escala_y=(float)GetScreenHeight()/680.0f;
        Camera2D camera={0};
        iniciar_foco();
        escala_interface=escala_x<escala_y?escala_x:escala_y;
        if(escala_interface<=0.0f) escala_interface=1.0f;
        const float escala_menu=tela==MENU?0.9f:1.0f;
        escala_interface*=escala_menu;
        margem_x=((float)GetScreenWidth()-960.0f*escala_interface)/2.0f;
        margem_y=((float)GetScreenHeight()-680.0f*escala_interface)/2.0f;
        if(menu_ampliado) {
            escala_interface=fminf(escala_interface*1.25f,
                fminf((float)GetScreenWidth()/852.0f,(float)GetScreenHeight()/543.0f)*escala_menu);
            margem_x=((float)GetScreenWidth()-960.0f*escala_interface)/2.0f;
            margem_y=(float)GetScreenHeight()/2.0f-289.5f*escala_interface;
            int largura_render=GetRenderWidth();
            if(largura_render>0) {
                float margem_direita=5.0f*(float)GetScreenWidth()/(float)largura_render;
                painel_menu.x=((float)GetScreenWidth()-margem_direita-margem_x)/escala_interface-painel_menu.width;
            }
        }
        if(tela==MENU && GetRenderWidth()>0) {
            float deslocamento=100.0f*(float)GetScreenWidth()/(float)GetRenderWidth();
            if(!menu_ampliado) deslocamento=fminf(deslocamento,margem_x+60.0f*escala_interface);
            margem_x-=deslocamento;
        }
        /* Alinha a origem da interface aos pixels reais do framebuffer. */
        if(GetScreenWidth()>0 && GetScreenHeight()>0 && GetRenderWidth()>0 && GetRenderHeight()>0) {
            float pixels_x=(float)GetRenderWidth()/(float)GetScreenWidth();
            float pixels_y=(float)GetRenderHeight()/(float)GetScreenHeight();
            margem_x=roundf(margem_x*pixels_x)/pixels_x;
            margem_y=roundf(margem_y*pixels_y)/pixels_y;
        }
        camera.offset=(Vector2){margem_x,margem_y};
        camera.zoom=escala_interface;
        BeginDrawing(); ClearBackground(fundo);
        float linha_y=margem_y+65.0f*escala_interface;
        DrawLineEx((Vector2){0,linha_y},(Vector2){(float)GetScreenWidth(),linha_y},
            escala_interface,(Color){65,73,96,255});
        BeginMode2D(camera);
        DrawText("JOGO DA FORCA", 60, 24, 24, verde);
        if(tela==MENU) {
            const char *inicio_titulo="Uma letra de ";
            const int tamanho_titulo=38;
            float titulo_y=135.0f-ajuste_y;
            if(GetRenderHeight()>0) titulo_y+=30.0f*(float)GetScreenHeight()/((float)GetRenderHeight()*escala_interface);
            DrawTextEx(fonte,inicio_titulo,(Vector2){70,titulo_y},tamanho_titulo,0.35f,texto);
            DrawTextEx(fonte,"cada vez.",(Vector2){70+MeasureText(inicio_titulo,tamanho_titulo),titulo_y},tamanho_titulo,0.35f,verde);
            DrawText("Chame alguém e comece uma rodada.",72,212-ajuste_y,20,suave);
            if(botao_com_foco((Rectangle){margem_menu,255-ajuste_y,240,48},"Jogar",verde,fundo,(Color){104,65,180,255})) { mensagem[0]=0; tela=MODO; }
            if(botao((Rectangle){margem_menu,313-ajuste_y,240,48},"Ver ranking",painel,texto)) tela=RANKING;
            if(botao((Rectangle){margem_menu,371-ajuste_y,240,48},"Perfis",painel,texto)) { perfis_ok=perfis_carregar(&perfis,arquivo_perfis); apelidos_ok=apelidos_carregar(&apelidos,arquivo_apelidos); pagina=0; mensagem[0]=0; tela=PERFIS; }
            if(botao((Rectangle){margem_menu,429-ajuste_y,240,48},"Histórico",painel,texto)) { free(historico); historico=NULL; historico_pagina=0; historico_por_perfil=0; historico_ok=historico_listar("historico-forca.txt",&historico,&historico_total); tela=HISTORICO; }
            if(botao((Rectangle){margem_menu,487-ajuste_y,240,48},"Sair",painel,texto)) { EndMode2D(); EndDrawing(); break; }
            if(sons_disponiveis) {
                if(botao((Rectangle){margem_menu,545-ajuste_y,240,44},sons_ativos?"Sons: ligados":"Sons: desligados",painel,texto)) sons_ativos=!sons_ativos;
            } else DrawText("Áudio indisponível",(int)margem_menu,558-ajuste_y,17,suave);
            DrawRectangleRounded(painel_menu,.08f,8,painel);
            EndMode2D();
            const Vector2 centro_desenho={202.5f,262.5f};
            camera.target=centro_desenho;
            camera.offset=(Vector2){
                margem_x+(painel_menu.x+painel_menu.width/2)*escala_interface,
                margem_y+(painel_menu.y+painel_menu.height/2)*escala_interface
            };
            BeginMode2D(camera);
            forca(6,6,6,0.0f,0.9f);
            EndMode2D();
            camera.target=(Vector2){0,0};
            camera.offset=(Vector2){margem_x,margem_y};
            BeginMode2D(camera);
        } else if(tela==MODO) {
            DrawText("Como você quer jogar?",60,90,34,texto);
            DrawText("Escolha o modo para começar a rodada.",80,150,20,suave);
            if(botao_com_foco((Rectangle){80,220,360,65},"Jogar sozinho",verde,fundo,(Color){104,65,180,255})) { modo_solo=1; adiv=0; limite=0; categoria=-1; mensagem[0]=0; tela=SOLO; }
            if(botao((Rectangle){500,220,360,65},"Duas pessoas",painel,texto)) { modo_solo=0; adiv=-1; limite=0; mensagem[0]=0; tela=PREPARAR; }
            if(botao((Rectangle){80,550,190,48},"Voltar",painel,texto)) tela=MENU;
        } else if(tela==SOLO) {
            DrawText("Prepare seu desafio",60,74,34,texto);
            DrawText("Seu perfil",80,123,17,suave);
            if(botao((Rectangle){80,147,360,48},nomes[0][0]?apelidos_nome(&apelidos,nomes[0]):"Selecionar perfil",painel,texto)) { perfis_ok=perfis_carregar(&perfis,arquivo_perfis); apelidos_ok=apelidos_carregar(&apelidos,arquivo_apelidos); selecao_jogador=0; pagina=0; mensagem[0]=0; tela=SELECIONAR; }
            DrawText("Escolha uma categoria (quantidade de palavras)",80,215,20,suave);
            if(botao((Rectangle){80,245,230,48},TextFormat("Geral (%zu)",categorias_quantidade_total()),categoria==CATEGORIAS_TOTAL?roxo:painel,texto)) categoria=CATEGORIAS_TOTAL;
            for(i=0;i<CATEGORIAS_TOTAL;i++) {
                Rectangle r={80.0f+(float)(i%3)*245,300.0f+(float)(i/3)*55,230,48};
                if(botao(r,TextFormat("%s (%zu)",categoria_nome(i),categoria_quantidade(i)),categoria==i?roxo:painel,texto)) categoria=i;
            }
            DrawText("Dificuldade",80,410,20,suave);
            if(botao((Rectangle){80,435,230,48},"Fácil: 6 erros",limite==6?roxo:painel,texto)) limite=6;
            if(botao((Rectangle){325,435,230,48},"Normal: 4 erros",limite==4?roxo:painel,texto)) limite=4;
            if(botao((Rectangle){570,435,230,48},"Difícil: 3 erros",limite==3?roxo:painel,texto)) limite=3;
            DrawText(mensagem,80,505,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,550,190,48},"Voltar",painel,texto)) { tela=MODO; mensagem[0]=0; }
            if(botao_com_foco((Rectangle){600,550,260,48},"Iniciar desafio",verde,fundo,(Color){104,65,180,255})) {
                if(!nomes[0][0]) snprintf(mensagem,sizeof mensagem,"Selecione um perfil.");
                else if(categoria<0) snprintf(mensagem,sizeof mensagem,"Escolha uma categoria.");
                else if(!limite) snprintf(mensagem,sizeof mensagem,"Escolha a dificuldade.");
                else {
                    int categoria_sorteada=categoria;
                    const char *palavra=sortear_palavra(categoria,palavra_anterior,&categoria_sorteada);
                    if(!palavra || !jogo_iniciar(&jogo,palavra,limite)) snprintf(mensagem,sizeof mensagem,"Não foi possível iniciar a rodada.");
                    else { strcpy(palavra_anterior,palavra); snprintf(tema,sizeof tema,"%s",categoria_nome(categoria_sorteada)); adiv=0; mensagem[0]=0; tela=JOGAR; }
                }
            }
        } else if(tela==PREPARAR) {
            Rectangle caixas[]={{90,280,360,48},{510,280,360,48}};
            DrawText("Escolha os jogadores", (960-MeasureText("Escolha os jogadores",34))/2, 110, 34, texto);
            DrawText("Jogador 1",270-MeasureText("Jogador 1",17)/2,250,17,suave);
            DrawText("Jogador 2",690-MeasureText("Jogador 2",17)/2,250,17,suave);
            if(botao(caixas[0],nomes[0][0]?apelidos_nome(&apelidos,nomes[0]):"Selecionar perfil",painel,texto)) { perfis_ok=perfis_carregar(&perfis,arquivo_perfis); apelidos_ok=apelidos_carregar(&apelidos,arquivo_apelidos); selecao_jogador=0; pagina=0; mensagem[0]=0; tela=SELECIONAR; }
            if(botao(caixas[1],nomes[1][0]?apelidos_nome(&apelidos,nomes[1]):"Selecionar perfil",painel,texto)) { perfis_ok=perfis_carregar(&perfis,arquivo_perfis); apelidos_ok=apelidos_carregar(&apelidos,arquivo_apelidos); selecao_jogador=1; pagina=0; mensagem[0]=0; tela=SELECIONAR; }
            DrawText(mensagem,(960-MeasureText(mensagem,18))/2,505,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,550,190,48},"Voltar",painel,texto)) { tela=MODO; mensagem[0]=0; }
            if(botao((Rectangle){600,550,260,48},"Continuar",verde,fundo)) {
                if(!nomes[0][0] || !nomes[1][0] || !strcmp(nomes[0],nomes[1])) snprintf(mensagem,sizeof mensagem,"Selecione dois perfis diferentes.");
                else { mensagem[0]=0; tela=CONFIGURAR; }
            }
        } else if(tela==CONFIGURAR) {
            DrawText("Configure a rodada",(960-MeasureText("Configure a rodada",34))/2,110,34,texto);
            DrawText("Quem vai adivinhar?",(960-MeasureText("Quem vai adivinhar?",20))/2,200,20,suave);
            if(botao((Rectangle){90,235,360,48},nomes[0][0]?apelidos_nome(&apelidos,nomes[0]):"Jogador 1",adiv==0?roxo:painel,texto) && nomes[0][0]) adiv=0;
            if(botao((Rectangle){510,235,360,48},nomes[1][0]?apelidos_nome(&apelidos,nomes[1]):"Jogador 2",adiv==1?roxo:painel,texto) && nomes[1][0]) adiv=1;
            DrawText("Dificuldade",(960-MeasureText("Dificuldade",20))/2,320,20,suave);
            if(botao((Rectangle){120,355,230,48},"Fácil: 6 erros",limite==6?roxo:painel,texto)) limite=6;
            if(botao((Rectangle){365,355,230,48},"Normal: 4 erros",limite==4?roxo:painel,texto)) limite=4;
            if(botao((Rectangle){610,355,230,48},"Difícil: 3 erros",limite==3?roxo:painel,texto)) limite=3;
            DrawText("Pontos: Fácil 1  |  Normal 3  |  Difícil 7",(960-MeasureText("Pontos: Fácil 1  |  Normal 3  |  Difícil 7",18))/2,425,18,suave);
            DrawText(mensagem,(960-MeasureText(mensagem,18))/2,485,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,550,190,48},"Voltar",painel,texto)) {tela=PREPARAR;mensagem[0]=0;}
            if(botao((Rectangle){600,550,260,48},"Continuar",verde,fundo)) {
                if(adiv<0) snprintf(mensagem,sizeof mensagem,"Escolha quem vai adivinhar.");
                else if(!limite) snprintf(mensagem,sizeof mensagem,"Escolha a dificuldade.");
                else { mensagem[0]=0; campo_ativo=0; mostrar_segredo=0; tela=SEGREDO; }
            }
        } else if(tela==SEGREDO) {
            Rectangle caixas[]={{80,220,780,52},{80,330,600,52}};
            DrawText("Defina a palavra",60,74,34,texto);
            DrawText(TextFormat("%s, escolha o tema e a palavra.",apelidos_nome(&apelidos,nomes[1-adiv])),80,132,20,suave);
            DrawText(TextFormat("%s deve desviar o olhar.",apelidos_nome(&apelidos,nomes[adiv])),80,160,18,suave);
            if(click && CheckCollisionPointRec(mouse_interface(),caixas[0])) campo_ativo=0;
            if(click && CheckCollisionPointRec(mouse_interface(),caixas[1])) campo_ativo=1;
            if(campo(caixas[0],"Tema",tema,campo_ativo==0,0)) campo_ativo=0;
            if(campo(caixas[1],"Palavra ou frase secreta (até 60 caracteres)",segredo,campo_ativo==1,!mostrar_segredo)) campo_ativo=1;
            if(botao((Rectangle){700,330,160,52},mostrar_segredo?"Ocultar":"Mostrar",painel,texto)) mostrar_segredo=!mostrar_segredo;
            while((cp=GetCharPressed())>0) inserir(campos[campo_ativo],caps[campo_ativo],cp,limites[campo_ativo]);
            if(IsKeyPressed(KEY_BACKSPACE)) apagar(campos[campo_ativo]);
            DrawText(mensagem,80,450,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,550,190,48},"Voltar",painel,texto)) { tela=CONFIGURAR; mensagem[0]=0; }
            if(botao((Rectangle){600,550,260,48},"Começar rodada",verde,fundo)) {
                if(!tema[0]) snprintf(mensagem,sizeof mensagem,"Informe um tema.");
                else if(!jogo_iniciar(&jogo,segredo,limite)) snprintf(mensagem,sizeof mensagem,"Use letras portuguesas e espaços na palavra.");
                else { if(!placar_ler(arquivo,nomes[0],&pontos[0]) || !placar_ler(arquivo,nomes[1],&pontos[1])) snprintf(mensagem,sizeof mensagem,"Não foi possível ler o placar."); else mensagem[0]=0; memset(segredo,0,sizeof segredo); tela=JOGAR; }
            }
        } else if(tela==JOGAR || tela==RESULTADO) {
            int letra=0;
            DrawRectangleRounded((Rectangle){40,80,300,465},.06f,8,painel);
            DrawRectangleRounded((Rectangle){360,80,560,485},.04f,8,(Color){27,34,51,255});
            forca(jogo.erros,jogo.max_erros,etapa_anterior,animacao_boneco,1.0f);
            if(tela==JOGAR) {
                DrawText("RODADA ATUAL",72,98,15,suave);
                DrawText(TextFormat("%s adivinha",apelidos_nome(&apelidos,nomes[adiv])),390,85,26,texto);
                DrawText(TextFormat("Tema: %s",tema),390,126,19,suave);
                if(modo_solo) DrawText("Modo solo - não soma pontos",390,155,19,roxo);
                else DrawText(TextFormat("%s %d  x  %d %s",apelidos_nome(&apelidos,nomes[0]),pontos[0],pontos[1],apelidos_nome(&apelidos,nomes[1])),390,155,19,roxo);
                DrawText("PALAVRA",390,205,16,suave);
                desenhar_palavra(&jogo,jogo.revelada,ultima_letra,animacao_letra);
                DrawText(TextFormat("Erros restantes: %d",jogo.max_erros-jogo.erros),390,320,19,verde);
                for(i=0;i<26;i++) {
                    Rectangle r={(float)(390+(i%9)*56),(float)(355+(i/9)*52),48,43};
                    char s[2]={(char)('A'+i),0};
                    int tentada=jogo.tentadas[i], acertou=tentada && strchr(jogo.bases,'a'+i)!=NULL;
                    Color cor=tentada?(acertou?(Color){72,130,89,255}:(Color){150,69,78,255}):roxo;
                    if(botao(r,s,cor,tentada?texto:fundo)) letra='a'+i;
                    if(tentada) DrawText(acertou?"+":"-",(int)r.x+36,(int)r.y+3,12,texto);
                }
                while((cp=GetCharPressed())>0) { if(cp>='A' && cp<='Z') letra=cp; else if(cp>='a' && cp<='z') letra=cp; }
                if(letra) {
                    int erros_antes=jogo.erros;
                    ResultadoTentativa r=jogo_tentar(&jogo,(char)letra);
                    char maiuscula=(char)(letra>='a' && letra<='z'?letra-('a'-'A'):letra);
                    mensagem[0]=0;
                    if(r==ACERTOU) { snprintf(feedback,sizeof feedback,"Boa! A letra %c aparece na palavra.",maiuscula); cor_feedback=verde; tempo_feedback=2.5f; }
                    else if(r==ERROU) { snprintf(feedback,sizeof feedback,"A letra %c não aparece na palavra.",maiuscula); cor_feedback=(Color){255,160,160,255}; tempo_feedback=2.5f; }
                    else if(r==REPETIDA) { snprintf(feedback,sizeof feedback,"Você já tentou a letra %c.",maiuscula); cor_feedback=suave; tempo_feedback=2.5f; }
                    if(r==ACERTOU) { ultima_letra=(char)(letra>='A' && letra<='Z'?letra+('a'-'A'):letra); animacao_letra=0.25f; }
                    if(r==ERROU) { etapa_anterior=erros_antes*6/jogo.max_erros; animacao_boneco=0.25f; }
                    if(jogo_estado(&jogo)==EM_ANDAMENTO) {
                        if(r==ACERTOU) tocar_som(SOM_ACERTO);
                        else if(r==ERROU) tocar_som(SOM_ERRO);
                    }
                }
                DrawText("+ Acerto    - Erro",390,508,14,suave);
                if(tempo_feedback>0.0f) desenhar_feedback(feedback,cor_feedback,tempo_feedback);
                else DrawText(mensagem,390,532,18,suave);
                if(jogo_estado(&jogo)!=EM_ANDAMENTO) {
                    HistoricoRegistro registro={0};
                    int adivinhou=jogo_estado(&jogo)==VITORIA;
                    tocar_som(adivinhou?SOM_VITORIA:SOM_DERROTA);
                    if(modo_solo) {
                        salvo=1;
                        if(adivinhou) snprintf(mensagem,sizeof mensagem,"%s venceu!",apelidos_nome(&apelidos,nomes[0]));
                        else snprintf(mensagem,sizeof mensagem,"Não foi dessa vez!");
                    } else { int vencedor=adivinhou?adiv:1-adiv; int ganho=jogo_pontos_por_dificuldade(jogo.max_erros); salvo=placar_registrar_pontos(arquivo,nomes[vencedor],ganho); if(salvo) pontos[vencedor]+=ganho; snprintf(mensagem,sizeof mensagem,"%s venceu!",apelidos_nome(&apelidos,nomes[vencedor])); }
                    registro.modo=modo_solo?'S':'D'; registro.resultado=adivinhou?'V':'D'; registro.erros_maximos=jogo.max_erros;
                    registro.situacao=modo_solo?'N':salvo?'P':'F'; registro.pontos=!modo_solo && salvo?jogo_pontos_por_dificuldade(jogo.max_erros):0;
                    strcpy(registro.jogador,nomes[adiv]);
                    if(!modo_solo) strcpy(registro.adversario,nomes[1-adiv]);
                    if(adivinhou) strcpy(registro.vencedor,nomes[adiv]);
                    else if(!modo_solo) strcpy(registro.vencedor,nomes[1-adiv]);
                    historico_salvo=historico_agora(registro.data) && historico_registrar("historico-forca.txt",&registro);
                    tela=RESULTADO;
                }
            } else {
                DrawText("FIM DA RODADA",72,98,15,suave);
                DrawText(mensagem,390,115,30,verde);
                DrawText("PALAVRA",390,205,16,suave);
                desenhar_palavra(&jogo,jogo.palavra,ultima_letra,animacao_letra);
                DrawText(TextFormat("Tema: %s",tema),390,320,18,suave);
                DrawText(TextFormat("Dificuldade: %s  |  Erros: %d de %d",historico_dificuldade(jogo.max_erros),jogo.erros,jogo.max_erros),390,350,18,suave);
                if(modo_solo) DrawText("Esta rodada não altera o placar.",390,400,18,suave);
                else if(salvo) DrawText(TextFormat("+%d ponto(s)",jogo_pontos_por_dificuldade(jogo.max_erros)),390,395,24,verde);
                if(!salvo) DrawText("Não foi possível salvar o placar.",390,525,17,(Color){255,160,160,255});
                if(!historico_salvo) DrawText("Não foi possível salvar o histórico.",390,548,17,(Color){255,160,160,255});
                if(botao((Rectangle){390,455,230,48},"Próxima rodada",verde,fundo)) { tela=modo_solo?SOLO:CONFIGURAR; if(!modo_solo) adiv=1-adiv; tema[0]=0; campo_ativo=0; mensagem[0]=0; }
                if(botao((Rectangle){635,455,200,48},"Menu inicial",painel,texto)) { tela=MENU; tema[0]=0; mensagem[0]=0; }
            }
        } else if(tela==RANKING) { ranking(&apelidos); if(botao((Rectangle){60,570,200,48},"Voltar",painel,texto)) tela=MENU;
        } else if(tela==HISTORICO) {
            size_t inicio=historico_pagina*5, j;
            DrawText("Histórico de partidas",60,85,32,texto);
            if(historico_por_perfil) DrawText(TextFormat("Perfil: %s",apelidos_nome(&apelidos,perfil_editado)),60,128,19,suave);
            if(!historico_ok) DrawText("Não foi possível ler o histórico.",60,180,20,(Color){255,160,160,255});
            else if(!historico_total) DrawText("Nenhuma partida registrada ainda.",60,180,20,suave);
            else for(j=0;j<5 && inicio+j<historico_total;j++) {
                HistoricoRegistro *r=&historico[historico_total-1-inicio-j]; int y=164+(int)j*65;
                DrawText(TextFormat("%s  |  %s  |  %s",r->data,r->modo=='S'?"Solo":"Duas pessoas",historico_dificuldade(r->erros_maximos)),65,y,17,suave);
                if(r->modo=='S') DrawText(TextFormat("%s  -  %s  -  0 pontos",apelidos_nome(&apelidos,r->jogador),r->resultado=='V'?"Vitória":"Derrota"),65,y+26,19,texto);
                else DrawText(TextFormat("%s x %s  |  Vencedor: %s  |  %d pontos%s",apelidos_nome(&apelidos,r->jogador),apelidos_nome(&apelidos,r->adversario),apelidos_nome(&apelidos,r->vencedor),r->pontos,r->situacao=='F'?" (não salvo)":""),65,y+26,19,texto);
            }
            if(historico_pagina>0 && botao((Rectangle){60,510,180,44},"Mais recentes",painel,texto)) historico_pagina--;
            if((historico_pagina+1)*5<historico_total && botao((Rectangle){260,510,180,44},"Mais antigas",painel,texto)) historico_pagina++;
            if(botao((Rectangle){60,570,200,48},"Voltar",painel,texto)) { free(historico); historico=NULL; historico_total=0; tela=historico_por_perfil?GERIR_PERFIL:MENU; }
        } else if(tela==PERFIS || tela==SELECIONAR) {
            int inicio=pagina*8, fim=inicio+8;
            DrawText(tela==PERFIS?"Perfis cadastrados":TextFormat("Perfil do jogador %d",selecao_jogador+1),60,85,32,texto);
            if(!perfis_ok || !apelidos_ok) DrawText("Não foi possível ler os perfis salvos.",60,145,20,(Color){255,160,160,255});
            else if(!perfis.total) DrawText("Nenhum perfil cadastrado. Adicione um perfil.",60,145,20,suave);
            if(fim>perfis.total) fim=perfis.total;
            for(i=inicio;i<fim;i++) {
                Rectangle r={60.0f+(float)((i-inicio)%2)*410,145.0f+(float)((i-inicio)/2)*72,380,52};
                if(perfis_ok && apelidos_ok && botao(r,apelidos_nome(&apelidos,perfis.nomes[i]),painel,texto)) {
                    if(tela==PERFIS) { strcpy(perfil_editado,perfis.nomes[i]); mensagem[0]=0; tela=GERIR_PERFIL; }
                    else if(!modo_solo && !strcmp(nomes[1-selecao_jogador],perfis.nomes[i])) snprintf(mensagem,sizeof mensagem,"Escolha um perfil diferente para cada jogador.");
                    else { if(!modo_solo && strcmp(nomes[selecao_jogador],perfis.nomes[i])) adiv=-1; strcpy(nomes[selecao_jogador],perfis.nomes[i]); mensagem[0]=0; tela=modo_solo?SOLO:PREPARAR; }
                }
            }
            DrawText(mensagem,60,450,18,(Color){255,160,160,255});
            if(pagina>0 && botao((Rectangle){60,480,150,44},"Anterior",painel,texto)) pagina--;
            if(fim<perfis.total && botao((Rectangle){220,480,150,44},"Próxima",painel,texto)) pagina++;
            if(botao((Rectangle){60,565,190,48},"Voltar",painel,texto)) { tela=tela==PERFIS?MENU:(modo_solo?SOLO:PREPARAR); mensagem[0]=0; }
            if(perfis_ok && apelidos_ok && botao_com_foco((Rectangle){600,565,260,48},"Adicionar perfil",verde,fundo,(Color){104,65,180,255})) { origem_perfil=tela; tela=NOVO_PERFIL; nome_novo[0]=0; mensagem[0]=0; }
        } else if(tela==NOVO_PERFIL) {
            DrawText("Adicionar perfil",60,85,32,texto);
            DrawText("Escolha um nome único, de até 9 bytes.",80,152,19,suave);
            campo((Rectangle){80,220,480,52},"Nome do perfil",nome_novo,1,0);
            while((cp=GetCharPressed())>0) inserir(nome_novo,sizeof nome_novo,cp,9);
            if(IsKeyPressed(KEY_BACKSPACE)) apagar(nome_novo);
            DrawText(mensagem,80,315,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,390,190,48},"Cancelar",painel,texto)) { tela=origem_perfil; mensagem[0]=0; }
            if(botao((Rectangle){380,390,210,48},"Salvar perfil",verde,fundo)) {
                size_t n=strlen(nome_novo);
                PerfilResultado r=(!n || nome_novo[0]==' ' || nome_novo[n-1]==' ') ? PERFIL_INVALIDO :
                    (apelidos_disponivel(&perfis,&apelidos,nome_novo,nome_novo) ? perfis_adicionar(&perfis,arquivo_perfis,nome_novo) : PERFIL_DUPLICADO);
                if(r==PERFIL_OK) { pagina=(perfis.total-1)/8; tela=origem_perfil; mensagem[0]=0; }
                else if(r==PERFIL_DUPLICADO) snprintf(mensagem,sizeof mensagem,"Esse nome já existe. Escolha outro.");
                else if(r==PERFIL_INVALIDO) snprintf(mensagem,sizeof mensagem,"Use um nome válido, sem espaços nas pontas.");
                else if(r==PERFIL_CHEIO) snprintf(mensagem,sizeof mensagem,"Limite de perfis atingido.");
                else snprintf(mensagem,sizeof mensagem,"Não foi possível salvar os perfis.");
            }
        } else if(tela==GERIR_PERFIL) {
            DrawText("Gerenciar perfil",60,85,32,texto);
            DrawText(TextFormat("Perfil: %s",apelidos_nome(&apelidos,perfil_editado)),80,165,24,suave);
            if(strcmp(apelidos_nome(&apelidos,perfil_editado),perfil_editado)) DrawText(TextFormat("Nome original do placar: %s",perfil_editado),80,200,17,suave);
            DrawText(mensagem,80,230,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,300,260,48},"Renomear",verde,fundo)) { strcpy(nome_novo,apelidos_nome(&apelidos,perfil_editado)); mensagem[0]=0; tela=RENOMEAR_PERFIL; }
            if(botao((Rectangle){360,300,260,48},"Excluir perfil",painel,texto)) { mensagem[0]=0; tela=CONFIRMAR_EXCLUSAO; }
            if(botao((Rectangle){80,370,260,48},"Estatísticas",painel,texto)) {
                free(historico); historico=NULL; historico_total=0;
                estatisticas_ok=historico_listar("historico-forca.txt",&historico,&historico_total);
                if(estatisticas_ok) historico_estatisticas(historico,historico_total,perfil_editado,&estatisticas);
                free(historico); historico=NULL; historico_total=0;
                pontos_perfil_ok=placar_ler(arquivo,perfil_editado,&pontos_perfil);
                tela=ESTATISTICAS;
            }
            if(botao((Rectangle){360,370,260,48},"Histórico",painel,texto)) {
                free(historico); historico=NULL; historico_total=0; historico_pagina=0;
                historico_por_perfil=1;
                historico_ok=historico_listar("historico-forca.txt",&historico,&historico_total);
                if(historico_ok) historico_total=historico_filtrar_perfil(historico,historico_total,perfil_editado);
                tela=HISTORICO;
            }
            if(botao((Rectangle){80,550,190,48},"Voltar",painel,texto)) { mensagem[0]=0; tela=PERFIS; }
        } else if(tela==ESTATISTICAS) {
            DrawText("Estatísticas do perfil",60,85,32,texto);
            DrawText(apelidos_nome(&apelidos,perfil_editado),80,145,26,verde);
            if(pontos_perfil_ok) DrawText(TextFormat("Pontos no placar: %d",pontos_perfil),80,195,22,texto);
            else DrawText("Não foi possível ler os pontos.",80,195,20,(Color){255,160,160,255});
            if(!estatisticas_ok) DrawText("Não foi possível ler o histórico.",80,255,20,(Color){255,160,160,255});
            else {
                DrawText(TextFormat("Partidas: %zu",estatisticas.partidas),80,250,22,texto);
                DrawText(TextFormat("Vitórias: %zu     Derrotas: %zu",estatisticas.vitorias,estatisticas.derrotas),80,290,22,texto);
                if(estatisticas.partidas) DrawText(TextFormat("Aproveitamento: %.0f%%",100.0*(double)estatisticas.vitorias/(double)estatisticas.partidas),80,330,22,texto);
                else DrawText("Aproveitamento: sem partidas",80,330,22,texto);
                DrawText(TextFormat("Solo: %zu     Em dupla: %zu",estatisticas.solo,estatisticas.dupla),80,370,22,texto);
            }
            if(botao((Rectangle){80,550,190,48},"Voltar",painel,texto)) tela=GERIR_PERFIL;
        } else if(tela==RENOMEAR_PERFIL) {
            DrawText("Renomear perfil",60,85,32,texto);
            DrawText("O histórico de pontos será preservado.",80,150,19,suave);
            campo((Rectangle){80,220,480,52},"Novo nome (até 9 bytes)",nome_novo,1,0);
            while((cp=GetCharPressed())>0) inserir(nome_novo,sizeof nome_novo,cp,9);
            if(IsKeyPressed(KEY_BACKSPACE)) apagar(nome_novo);
            DrawText(mensagem,80,315,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,390,190,48},"Cancelar",painel,texto)) { mensagem[0]=0; tela=GERIR_PERFIL; }
            if(botao((Rectangle){380,390,210,48},"Salvar nome",verde,fundo)) {
                PerfilResultado r=apelidos_renomear(&perfis,&apelidos,arquivo_apelidos,arquivo,perfil_editado,nome_novo);
                if(r==PERFIL_OK) { mensagem[0]=0; tela=GERIR_PERFIL; }
                else if(r==PERFIL_DUPLICADO) snprintf(mensagem,sizeof mensagem,"Nome em uso por outro perfil ou histórico.");
                else if(r==PERFIL_INVALIDO) snprintf(mensagem,sizeof mensagem,"Use um nome válido, sem espaços nas pontas.");
                else snprintf(mensagem,sizeof mensagem,"Não foi possível salvar o novo nome.");
            }
        } else if(tela==CONFIRMAR_EXCLUSAO) {
            DrawText("Excluir perfil?",60,85,32,texto);
            DrawText(TextFormat("Remover %s da lista de perfis?",apelidos_nome(&apelidos,perfil_editado)),80,155,22,texto);
            DrawText("O histórico de pontos será mantido.",80,200,19,suave);
            DrawText("Recriar o nome original recupera o histórico.",80,230,19,suave);
            DrawText(mensagem,80,300,18,(Color){255,160,160,255});
            if(botao((Rectangle){80,390,190,48},"Cancelar",painel,texto)) { mensagem[0]=0; tela=GERIR_PERFIL; }
            if(botao((Rectangle){380,390,220,48},"Excluir perfil",(Color){180,76,88,255},texto)) {
                PerfilResultado r=perfis_remover(&perfis,arquivo_perfis,perfil_editado);
                if(r==PERFIL_OK) {
                    for(i=0;i<2;i++) if(!strcmp(nomes[i],perfil_editado)) { nomes[i][0]=0; adiv=-1; }
                    if(pagina>0 && pagina*8>=perfis.total) pagina--;
                    mensagem[0]=0; tela=PERFIS;
                } else snprintf(mensagem,sizeof mensagem,"Não foi possível excluir o perfil.");
            }
        }
        if(tela!=tela_desenhada) { foco=-1; total_foco=0; }
        else { total_foco=itens_foco<128?itens_foco:128; memcpy(posicoes_anteriores,posicoes_atuais,(size_t)total_foco*sizeof *posicoes_atuais); }
        if(tela!=tela_desenhada && tela==JOGAR) { animacao_letra=0.0f; animacao_boneco=0.0f; etapa_anterior=0; ultima_letra=0; tempo_feedback=0.0f; feedback[0]=0; }
        if(tela==JOGAR && tempo_feedback>0.0f) { tempo_feedback-=GetFrameTime(); if(tempo_feedback<0.0f) tempo_feedback=0.0f; }
        if(animacao_letra>0.0f) { animacao_letra-=GetFrameTime(); if(animacao_letra<0.0f) animacao_letra=0.0f; }
        if(animacao_boneco>0.0f) { animacao_boneco-=GetFrameTime(); if(animacao_boneco<0.0f) animacao_boneco=0.0f; }
        if(tela!=tela_desenhada) transicao_restante=0.20f;
        else if(transicao_restante>0.0f) {
            Color cobertura=fundo;
            cobertura.a=(unsigned char)(160.0f*transicao_restante/0.20f);
            DrawRectangle(0,0,960,680,cobertura);
            transicao_restante-=GetFrameTime();
        }
        EndMode2D();
        EndDrawing();
    }
    free(historico);
    encerrar_sons();
    if(fonte_carregada) UnloadFont(fonte);
    CloseWindow(); return 0;
}
