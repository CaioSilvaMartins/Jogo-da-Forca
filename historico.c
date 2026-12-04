#include "historico.h"
#include <string.h>

size_t historico_filtrar_perfil(HistoricoRegistro *registros, size_t total, const char *perfil) {
    size_t i, encontrados=0;
    if(!perfil || !perfil[0]) return 0;
    for(i=0;i<total;i++) {
        HistoricoRegistro *r=&registros[i];
        if(!strcmp(r->jogador,perfil) || (r->modo=='D' && !strcmp(r->adversario,perfil)))
            registros[encontrados++]=*r;
    }
    return encontrados;
}

void historico_estatisticas(const HistoricoRegistro *registros, size_t total,
                            const char *perfil, HistoricoEstatisticas *estatisticas) {
    size_t i;
    memset(estatisticas, 0, sizeof *estatisticas);
    for (i = 0; i < total; i++) {
        const HistoricoRegistro *r = &registros[i];
        if (strcmp(r->jogador, perfil) &&
            (r->modo != 'D' || strcmp(r->adversario, perfil))) continue;
        estatisticas->partidas++;
        if (r->modo == 'S') estatisticas->solo++; else estatisticas->dupla++;
        if (!strcmp(r->vencedor, perfil)) estatisticas->vitorias++;
        else estatisticas->derrotas++;
    }
}
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char *historico_dificuldade(int erros) {
    if(erros==6) return "Fácil";
    if(erros==4) return "Normal";
    if(erros==3) return "Difícil";
    return NULL;
}
int historico_agora(char data[20]) {
    time_t agora=time(NULL); struct tm *local;
    if(agora==(time_t)-1 || !(local=localtime(&agora))) return 0;
    return strftime(data,20,"%Y-%m-%d %H:%M:%S",local)==19;
}
static int nome_valido(const char *s, int permitir_vazio) {
    size_t i,n=strlen(s);
    if(n>9 || (!n && !permitir_vazio)) return 0;
    for(i=0;i<n;i++) if((unsigned char)s[i]<32 || (unsigned char)s[i]==127) return 0;
    return 1;
}
static int data_valida(const char *s) {
    size_t i;
    if(strlen(s)!=19) return 0;
    for(i=0;i<19;i++) {
        char esperado= i==4 || i==7 ? '-' : i==10 ? ' ' : i==13 || i==16 ? ':' : 0;
        if(esperado ? s[i]!=esperado : (s[i]<'0' || s[i]>'9')) return 0;
    }
    return 1;
}
static int valido(const HistoricoRegistro *r) {
    if(!data_valida(r->data) || !nome_valido(r->jogador,0) || !historico_dificuldade(r->erros_maximos)) return 0;
    if(r->resultado!='V' && r->resultado!='D') return 0;
    if(r->modo=='S') return !r->adversario[0] && r->situacao=='N' && r->pontos==0 &&
        ((r->resultado=='V' && !strcmp(r->vencedor,r->jogador)) || (r->resultado=='D' && !r->vencedor[0]));
    if(r->modo!='D' || !nome_valido(r->adversario,0) || !strcmp(r->jogador,r->adversario)) return 0;
    if(strcmp(r->vencedor,r->resultado=='V'?r->jogador:r->adversario)) return 0;
    if(r->situacao=='F') return r->pontos==0;
    return r->situacao=='P' && r->pontos==(r->erros_maximos==6?1:r->erros_maximos==4?3:7);
}
int historico_registrar(const char *arquivo,const HistoricoRegistro *r) {
    FILE *f; int ok; HistoricoRegistro *anteriores=NULL; size_t total=0;
    if(!valido(r)) return 0;
    if(!historico_listar(arquivo,&anteriores,&total)) return 0;
    free(anteriores);
    f=fopen(arquivo,"a"); if(!f) return 0;
    ok=fprintf(f,"%s\t%c\t%s\t%s\t%d\t%c\t%s\t%d\t%c\n",r->data,r->modo,r->jogador,r->adversario,r->erros_maximos,r->resultado,r->vencedor,r->pontos,r->situacao)>=0;
    return fclose(f)==0 && ok;
}
static int ler_linha(char *linha, HistoricoRegistro *r) {
    char *campos[9], *p=linha; int i; size_t n=strlen(linha);
    if(!n || linha[n-1]!='\n') return 0;
    linha[--n]=0; campos[0]=p;
    for(i=1;i<9;i++) { p=strchr(p,'\t'); if(!p) return 0; *p++=0; campos[i]=p; }
    if(strchr(campos[8],'\t') || strlen(campos[0])!=19 || strlen(campos[1])!=1 || strlen(campos[5])!=1 || strlen(campos[8])!=1) return 0;
    if(strlen(campos[2])>=sizeof r->jogador || strlen(campos[3])>=sizeof r->adversario || strlen(campos[6])>=sizeof r->vencedor || strlen(campos[4])!=1 || strlen(campos[7])!=1) return 0;
    memset(r,0,sizeof *r); strcpy(r->data,campos[0]); r->modo=campos[1][0];
    strcpy(r->jogador,campos[2]); strcpy(r->adversario,campos[3]); r->erros_maximos=campos[4][0]-'0';
    r->resultado=campos[5][0]; strcpy(r->vencedor,campos[6]); r->pontos=campos[7][0]-'0'; r->situacao=campos[8][0];
    return valido(r);
}
int historico_listar(const char *arquivo, HistoricoRegistro **registros, size_t *total) {
    FILE *f=fopen(arquivo,"r"); HistoricoRegistro *lista=NULL, r; char linha[256]; size_t n=0, capacidade=0;
    *registros=NULL; *total=0;
    if(!f) return errno==ENOENT;
    while(fgets(linha,sizeof linha,f)) {
        HistoricoRegistro *nova;
        if(!ler_linha(linha,&r)) { free(lista); fclose(f); return 0; }
        if(n==capacidade) {
            size_t proxima=capacidade?capacidade*2:16;
            if(proxima<capacidade || proxima>SIZE_MAX/sizeof *lista) { free(lista); fclose(f); return 0; }
            nova=realloc(lista,proxima*sizeof *lista); if(!nova) { free(lista); fclose(f); return 0; }
            lista=nova; capacidade=proxima;
        }
        lista[n++]=r;
    }
    if(ferror(f)) { free(lista); fclose(f); return 0; }
    if(fclose(f)!=0) { free(lista); return 0; }
    *registros=lista; *total=n; return 1;
}
int historico_mostrar(const char *arquivo) {
    HistoricoRegistro *lista; size_t n,i;
    puts("\n=== PARTIDAS DETALHADAS ===");
    if(!historico_listar(arquivo,&lista,&n)) return 0;
    if(!n) puts("Nenhuma partida detalhada registrada ainda.");
    for(i=n;i>0;i--) {
        HistoricoRegistro *r=&lista[i-1];
        if(r->modo=='S') printf("%s | Solo | %s | %s | %s | 0 pontos\n",r->data,r->jogador,historico_dificuldade(r->erros_maximos),r->resultado=='V'?"Vitória":"Derrota");
        else printf("%s | Dupla | %s x %s | %s | Vencedor: %s | %d pontos%s\n",r->data,r->jogador,r->adversario,historico_dificuldade(r->erros_maximos),r->vencedor,r->pontos,r->situacao=='F'?" (placar não salvo)":"");
    }
    free(lista); return 1;
}
