#include "audio.h"
#include "raylib.h"
#include <math.h>
#include <stdlib.h>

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
void iniciar_sons(void) {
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
void tocar_som(TipoSom tipo) {
    if(tipo>=0 && tipo<SONS_TOTAL && audio_pronto && sons_ativos && IsSoundValid(sons[tipo])) PlaySound(sons[tipo]);
}
void encerrar_sons(void) {
    int i;
    if(!audio_pronto) return;
    for(i=0;i<SONS_TOTAL;i++) if(IsSoundValid(sons[i])) UnloadSound(sons[i]);
    CloseAudioDevice();
}
int sons_estao_disponiveis(void) { return sons_disponiveis; }
int sons_estao_ativos(void) { return sons_ativos; }
void alternar_sons(void) { if(sons_disponiveis) sons_ativos=!sons_ativos; }
