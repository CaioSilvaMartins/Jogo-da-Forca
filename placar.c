#include "placar.h"
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Linhas antigas possuem apenas o nome e valem um ponto. */
static int registro(char *linha, int *pontos) {
    size_t n=strlen(linha); char *sep;
    if(!n || linha[n-1]!='\n') return 0;
    linha[--n]='\0';
    if(!n) return 0;
    *pontos=1;
    sep=strrchr(linha,'\t');
    if(sep && (!strcmp(sep+1,"1") || !strcmp(sep+1,"3") || !strcmp(sep+1,"7"))) {
        *pontos=sep[1]-'0'; *sep='\0';
        if(!linha[0]) return 0;
    }
    return 1;
}

int placar_ler(const char *arquivo, const char *nome, int *pontos) {
    FILE *f=fopen(arquivo,"r"); char linha[256]; int valor, total=0;
    *pontos=0;
    if(!f) return errno==ENOENT;
    while(fgets(linha,sizeof linha,f)) {
        if(!registro(linha,&valor)) { fclose(f); return 0; }
        if(!strcmp(linha,nome)) { if(total>INT_MAX-valor) { fclose(f); return 0; } total+=valor; }
    }
    if(ferror(f)) { fclose(f); return 0; }
    if(fclose(f)!=0) return 0;
    *pontos=total; return 1;
}
int placar_registrar_pontos(const char *arquivo, const char *vencedor, int pontos) {
    FILE *f; int ok, total;
    if(!vencedor[0] || strchr(vencedor,'\n') || strchr(vencedor,'\r') || strchr(vencedor,'\t') || (pontos!=1 && pontos!=3 && pontos!=7)) return 0;
    if(!placar_ler(arquivo,vencedor,&total) || total>INT_MAX-pontos) return 0;
    f=fopen(arquivo,"a"); if(!f) return 0;
    ok=fprintf(f,"%s\t%d\n",vencedor,pontos)>=0;
    return fclose(f)==0 && ok;
}
int placar_registrar(const char *arquivo, const char *vencedor) { return placar_registrar_pontos(arquivo,vencedor,1); }

static int comparar(const void *a, const void *b) {
    const PlacarEntrada *x=a,*y=b;
    if(x->pontos!=y->pontos) return x->pontos<y->pontos?1:-1;
    return strcmp(x->nome,y->nome);
}
int placar_listar(const char *arquivo, PlacarEntrada **saida, size_t *quantidade) {
    FILE *f=fopen(arquivo,"r"); PlacarEntrada *lista=NULL; size_t total=0,i; char linha[256]; int valor;
    *saida=NULL; *quantidade=0;
    if(!f) return errno==ENOENT;
    while(fgets(linha,sizeof linha,f)) {
        PlacarEntrada *nova;
        if(!registro(linha,&valor)) { free(lista); fclose(f); return 0; }
        for(i=0;i<total && strcmp(lista[i].nome,linha);i++) {}
        if(i==total) {
            if(total>=SIZE_MAX/sizeof *lista) { free(lista); fclose(f); return 0; }
            nova=realloc(lista,(total+1)*sizeof *lista);
            if(!nova) { free(lista); fclose(f); return 0; }
            lista=nova; strcpy(lista[i].nome,linha); lista[i].pontos=0; total++;
        }
        if(lista[i].pontos>INT_MAX-valor) { free(lista); fclose(f); return 0; }
        lista[i].pontos+=valor;
    }
    if(ferror(f)) { free(lista); fclose(f); return 0; }
    if(fclose(f)!=0) { free(lista); return 0; }
    if(total) qsort(lista,total,sizeof *lista,comparar);
    *saida=lista; *quantidade=total; return 1;
}
int placar_mostrar_ranking(const char *arquivo) {
    PlacarEntrada *lista; size_t total,i;
    puts("\n=== RANKING DE PONTOS ===");
    if(!placar_listar(arquivo,&lista,&total)) return 0;
    if(!total) puts("Ainda nao ha pontos registrados.");
    for(i=0;i<total;i++) printf("%zu. %s - %d ponto(s)\n",i+1,lista[i].nome,lista[i].pontos);
    free(lista); return 1;
}
int placar_mostrar_historico(const char *arquivo) {
    FILE *f=fopen(arquivo,"r"); char linha[256]; unsigned long numero=0; int valor;
    puts("\n=== HISTORICO DE PONTOS ===");
    if(!f) { if(errno==ENOENT) { puts("Ainda nao ha pontos registrados."); return 1; } return 0; }
    while(fgets(linha,sizeof linha,f)) {
        if(!registro(linha,&valor)) { fclose(f); return 0; }
        printf("%lu. %s - %d ponto(s)\n",++numero,linha,valor);
    }
    if(ferror(f)) { fclose(f); return 0; }
    if(fclose(f)!=0) return 0;
    if(!numero) puts("Ainda nao ha pontos registrados.");
    return 1;
}

