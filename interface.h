#ifndef INTERFACE_H
#define INTERFACE_H
#include "raylib.h"
void iniciar_foco(void);
void interface_finalizar_foco(int mudou);
void interface_transformar(float escala, float x, float y);
void iniciar_fonte(void);
void interface_encerrar(void);
Font interface_fonte(void);
void texto_ui(const char *texto, int x, int y, int tamanho, Color cor);
int medir_ui(const char *texto, int tamanho);
void recortar_interface(int x, int y, int largura, int altura);
Vector2 mouse_interface(void);
int botao_com_foco(Rectangle r, const char *texto, Color cor, Color tinta, Color cor_foco);
int botao(Rectangle r, const char *texto, Color cor, Color tinta);
int campo(Rectangle r, const char *titulo, const char *valor, int ativo, int secreto);
void desenhar_feedback(const char *mensagem, Color cor, float restante);
#endif
