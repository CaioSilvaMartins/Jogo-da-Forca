#include "audio.h"
#include "raylib.h"
#include <assert.h>

static int dispositivo=0, criados=0, tocados=0, liberados=0, fechados=0;
void InitAudioDevice(void) {}
bool IsAudioDeviceReady(void) { return dispositivo!=0; }
void CloseAudioDevice(void) { fechados++; }
Sound LoadSoundFromWave(Wave onda) {
    Sound som={0};
    assert(onda.data && onda.sampleRate==22050 && onda.sampleSize==16 && onda.channels==1 && onda.frameCount>0);
    som.frameCount=onda.frameCount; criados++; return som;
}
bool IsSoundValid(Sound som) { return som.frameCount>0; }
void PlaySound(Sound som) { assert(IsSoundValid(som)); tocados++; }
void UnloadSound(Sound som) { assert(IsSoundValid(som)); liberados++; }
int main(void) {
    iniciar_sons(); assert(!sons_estao_disponiveis());
    tocar_som(SOM_ACERTO); encerrar_sons(); assert(tocados==0 && fechados==0);
    dispositivo=1; iniciar_sons(); assert(sons_estao_disponiveis() && sons_estao_ativos() && criados==4);
    tocar_som(SOM_ACERTO); tocar_som(SOM_ERRO); tocar_som(SOM_VITORIA); tocar_som(SOM_DERROTA);
    assert(tocados==4);
    alternar_sons(); assert(!sons_estao_ativos()); tocar_som(SOM_ACERTO); assert(tocados==4);
    alternar_sons(); assert(sons_estao_ativos()); tocar_som(SOM_ERRO); assert(tocados==5);
    encerrar_sons(); assert(liberados==4 && fechados==1); return 0;
}
