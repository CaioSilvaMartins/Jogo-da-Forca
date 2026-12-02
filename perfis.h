#ifndef PERFIS_H
#define PERFIS_H
#define PERFIL_NOME 10
#define PERFIS_MAX 100
#define APELIDOS_MAX 1000
typedef struct { char nomes[PERFIS_MAX][PERFIL_NOME]; int total; } Perfis;
typedef struct { char id[PERFIL_NOME]; char nome[PERFIL_NOME]; } Apelido;
typedef struct { Apelido itens[APELIDOS_MAX]; int total; } Apelidos;
typedef enum { PERFIL_OK, PERFIL_INVALIDO, PERFIL_DUPLICADO, PERFIL_CHEIO, PERFIL_ERRO } PerfilResultado;
int perfis_carregar(Perfis *p, const char *caminho);
PerfilResultado perfis_adicionar(Perfis *p, const char *caminho, const char *nome);
PerfilResultado perfis_remover(Perfis *p, const char *caminho, const char *id);
int apelidos_carregar(Apelidos *a, const char *caminho);
const char *apelidos_nome(const Apelidos *a, const char *id);
int apelidos_disponivel(const Perfis *p, const Apelidos *a, const char *id, const char *nome);
PerfilResultado apelidos_renomear(const Perfis *p, Apelidos *a, const char *caminho, const char *placar, const char *id, const char *nome);
#endif

