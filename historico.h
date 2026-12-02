#ifndef HISTORICO_H
#define HISTORICO_H
#include <stddef.h>

typedef struct {
    char data[20];
    char jogador[10];
    char adversario[10];
    char vencedor[10];
    char modo; /* S: solo; D: duas pessoas */
    char resultado; /* V: adivinhou; D: nao adivinhou */
    char situacao; /* N: sem pontos; P: pontos salvos; F: falha ao salvar pontos */
    int erros_maximos;
    int pontos;
} HistoricoRegistro;

int historico_agora(char data[20]);
int historico_registrar(const char *arquivo, const HistoricoRegistro *registro);
int historico_listar(const char *arquivo, HistoricoRegistro **registros, size_t *total);
const char *historico_dificuldade(int erros_maximos);
int historico_mostrar(const char *arquivo);
#endif
