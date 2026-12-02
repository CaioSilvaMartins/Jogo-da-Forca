#include "perfis.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#endif

static int valido(const char *nome) {
    size_t i, n = strlen(nome);
    if (!n || n >= PERFIL_NOME || nome[0] == ' ' || nome[n-1] == ' ') return 0;
    for (i=0;i<n;i++) if ((unsigned char)nome[i] < 32 || (unsigned char)nome[i] == 127) return 0;
    return 1;
}
static int igual(const char *a, const char *b) {
    while (*a && *b) {
        unsigned char x=(unsigned char)*a++, y=(unsigned char)*b++;
        if(x>='A' && x<='Z') x=(unsigned char)(x+32);
        if(y>='A' && y<='Z') y=(unsigned char)(y+32);
        if(x!=y) return 0;
    }
    return *a == *b;
}
int perfis_carregar(Perfis *p, const char *caminho) {
    FILE *f=fopen(caminho,"r"); char linha[256]; Perfis novo={0};
    if(!f) { if(errno==ENOENT) { *p=novo; return 1; } return 0; }
    while(fgets(linha,sizeof linha,f)) {
        size_t n=strlen(linha); int i;
        if(!n || linha[n-1]!='\n') { fclose(f); return 0; }
        linha[--n]=0;
        if(!valido(linha) || novo.total==PERFIS_MAX) { fclose(f); return 0; }
        for(i=0;i<novo.total;i++) if(igual(novo.nomes[i],linha)) { fclose(f); return 0; }
        strcpy(novo.nomes[novo.total++],linha);
    }
    if(ferror(f)) { fclose(f); return 0; }
    if(fclose(f)!=0) return 0;
    *p=novo; return 1;
}
PerfilResultado perfis_adicionar(Perfis *p, const char *caminho, const char *nome) {
    int i, ok; FILE *f; Perfis atual;
    if(!valido(nome)) return PERFIL_INVALIDO;
    if(!perfis_carregar(&atual,caminho)) return PERFIL_ERRO;
    for(i=0;i<atual.total;i++) if(igual(atual.nomes[i],nome)) return PERFIL_DUPLICADO;
    if(atual.total==PERFIS_MAX) return PERFIL_CHEIO;
    f=fopen(caminho,"a"); if(!f) return PERFIL_ERRO;
    ok=fprintf(f,"%s\n",nome)>=0;
    if(fclose(f)!=0 || !ok) return PERFIL_ERRO;
    strcpy(atual.nomes[atual.total++],nome); *p=atual;
    return PERFIL_OK;
}

/* Arquivos temporarios sao criados sem sobrescrever um arquivo existente. */
static FILE *abrir_temporario(const char *caminho, char *tmp, size_t tamanho) {
    int n=snprintf(tmp,tamanho,"%s.tmp",caminho);
    if(n<0 || (size_t)n>=tamanho) return NULL;
    return fopen(tmp,"wx");
}
static int substituir(const char *tmp, const char *destino) {
#ifdef _WIN32
    return MoveFileExA(tmp,destino,MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)!=0;
#else
    return rename(tmp,destino)==0;
#endif
}

PerfilResultado perfis_remover(Perfis *p, const char *caminho, const char *id) {
    Perfis atual; FILE *f; char tmp[1024]; int i, encontrado=-1, ok=1;
    if(!perfis_carregar(&atual,caminho)) return PERFIL_ERRO;
    for(i=0;i<atual.total;i++) if(!strcmp(atual.nomes[i],id)) { encontrado=i; break; }
    if(encontrado<0) return PERFIL_INVALIDO;
    f=abrir_temporario(caminho,tmp,sizeof tmp); if(!f) return PERFIL_ERRO;
    for(i=0;i<atual.total;i++) if(i!=encontrado && fprintf(f,"%s\n",atual.nomes[i])<0) ok=0;
    if(fclose(f)!=0) ok=0;
    if(!ok || !substituir(tmp,caminho)) { remove(tmp); return PERFIL_ERRO; }
    for(i=encontrado;i<atual.total-1;i++) strcpy(atual.nomes[i],atual.nomes[i+1]);
    atual.total--; *p=atual; return PERFIL_OK;
}

int apelidos_carregar(Apelidos *a, const char *caminho) {
    FILE *f=fopen(caminho,"r"); char linha[256]; Apelidos novo={0};
    if(!f) { if(errno==ENOENT) { *a=novo; return 1; } return 0; }
    while(fgets(linha,sizeof linha,f)) {
        size_t n=strlen(linha); char *sep; int i;
        if(!n || linha[n-1]!='\n') { fclose(f); return 0; }
        linha[--n]=0; sep=strchr(linha,'\t');
        if(!sep || strchr(sep+1,'\t')) { fclose(f); return 0; }
        *sep++=0;
        if(!valido(linha) || !valido(sep) || novo.total==APELIDOS_MAX) { fclose(f); return 0; }
        for(i=0;i<novo.total;i++) if(!strcmp(novo.itens[i].id,linha)) { fclose(f); return 0; }
        strcpy(novo.itens[novo.total].id,linha); strcpy(novo.itens[novo.total].nome,sep); novo.total++;
    }
    if(ferror(f)) { fclose(f); return 0; }
    if(fclose(f)!=0) return 0;
    *a=novo; return 1;
}
const char *apelidos_nome(const Apelidos *a, const char *id) {
    int i; for(i=0;i<a->total;i++) if(!strcmp(a->itens[i].id,id)) return a->itens[i].nome;
    return id;
}
int apelidos_disponivel(const Perfis *p, const Apelidos *a, const char *id, const char *nome) {
    int i;
    if(!valido(nome)) return 0;
    for(i=0;i<p->total;i++) if(strcmp(p->nomes[i],id) && (igual(p->nomes[i],nome) || igual(apelidos_nome(a,p->nomes[i]),nome))) return 0;
    for(i=0;i<a->total;i++) if(strcmp(a->itens[i].id,id) && (igual(a->itens[i].id,nome) || igual(a->itens[i].nome,nome))) return 0;
    return 1;
}
PerfilResultado apelidos_renomear(const Perfis *p, Apelidos *a, const char *caminho, const char *placar, const char *id, const char *nome) {
    Apelidos atual; FILE *f; char tmp[1024], linha[256]; int i, existe=0, ok=1, destino=-1;
    if(!valido(nome)) return PERFIL_INVALIDO;
    if(!apelidos_carregar(&atual,caminho)) return PERFIL_ERRO;
    for(i=0;i<p->total;i++) if(!strcmp(p->nomes[i],id)) existe=1;
    if(!existe) return PERFIL_INVALIDO;
    if(!apelidos_disponivel(p,&atual,id,nome)) return PERFIL_DUPLICADO;
    f=fopen(placar,"r");
    if(!f && errno!=ENOENT) return PERFIL_ERRO;
    if(f) {
        while(fgets(linha,sizeof linha,f)) {
            size_t n=strlen(linha); char *sep;
            if(!n || linha[n-1]!='\n') { fclose(f); return PERFIL_ERRO; }
            linha[--n]=0;
            sep=strrchr(linha,'\t');
            if(sep && (!strcmp(sep+1,"1") || !strcmp(sep+1,"3") || !strcmp(sep+1,"7"))) *sep=0;
            if(igual(linha,nome) && strcmp(linha,id)) { fclose(f); return PERFIL_DUPLICADO; }
        }
        if(ferror(f)) { fclose(f); return PERFIL_ERRO; }
        if(fclose(f)!=0) return PERFIL_ERRO;
    }
    for(i=0;i<atual.total;i++) if(!strcmp(atual.itens[i].id,id)) { destino=i; break; }
    if(destino<0) { if(atual.total==APELIDOS_MAX) return PERFIL_CHEIO; destino=atual.total++; strcpy(atual.itens[destino].id,id); }
    strcpy(atual.itens[destino].nome,nome);
    f=abrir_temporario(caminho,tmp,sizeof tmp); if(!f) return PERFIL_ERRO;
    for(i=0;i<atual.total;i++) if(fprintf(f,"%s\t%s\n",atual.itens[i].id,atual.itens[i].nome)<0) ok=0;
    if(fclose(f)!=0) ok=0;
    if(!ok || !substituir(tmp,caminho)) { remove(tmp); return PERFIL_ERRO; }
    *a=atual; return PERFIL_OK;
}

