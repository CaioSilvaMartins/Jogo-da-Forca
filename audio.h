#ifndef AUDIO_H
#define AUDIO_H
typedef enum { SOM_ACERTO, SOM_ERRO, SOM_VITORIA, SOM_DERROTA, SONS_TOTAL } TipoSom;
void iniciar_sons(void);
void tocar_som(TipoSom tipo);
void encerrar_sons(void);
int sons_estao_disponiveis(void);
int sons_estao_ativos(void);
void alternar_sons(void);
#endif
