#ifndef PLACAR_H
#define PLACAR_H
#include <stddef.h>
typedef struct { char nome[256]; int pontos; } PlacarEntrada;
int placar_ler(const char *arquivo, const char *nome, int *pontos);
int placar_registrar(const char *arquivo, const char *vencedor);
int placar_registrar_pontos(const char *arquivo, const char *vencedor, int pontos);
int placar_listar(const char *arquivo, PlacarEntrada **lista, size_t *total);
int placar_mostrar_ranking(const char *arquivo);
int placar_mostrar_historico(const char *arquivo);
#endif

