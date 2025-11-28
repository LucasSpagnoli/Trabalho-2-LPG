#include "Evento.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void le_evento(Evento *p){
    printf("\n--- Novo Evento ---\n");
    le_data(&p->data); 
    
    while(1){
        printf("Horario Inicio (hh mm): ");
        if(scanf("%d %d", &p->inicio.hora, &p->inicio.minuto) == 2){
            if(p->inicio.hora >= 0 && p->inicio.hora <= 23 && p->inicio.minuto >= 0 && p->inicio.minuto <= 59) break;
            printf("ERRO: Horario invalido (0-23h e 0-59m).\n");
        } else {
            printf("ERRO: Digite apenas numeros inteiros.\n");
            limpar_buffer();
        }
    }

    while(1){
        printf("Horario Fim (hh mm): ");
        if(scanf("%d %d", &p->fim.hora, &p->fim.minuto) == 2){
            if(p->fim.hora >= 0 && p->fim.hora <= 23 && p->fim.minuto >= 0 && p->fim.minuto <= 59) break;
            printf("ERRO: Horario invalido (0-23h e 0-59m).\n");
        } else {
            printf("ERRO: Digite apenas numeros inteiros.\n");
            limpar_buffer();
        }
    }
    
    printf("Descricao: ");
    scanf(" %49[^\n]", p->descricao); 
    
    printf("Local: ");
    scanf(" %49[^\n]", p->local);
}

void mostra_evento(Evento x){
    printf("Data: ");
    mostra_data(x.data);
    printf(" | %02d:%02d as %02d:%02d\n", x.inicio.hora, x.inicio.minuto, x.fim.hora, x.fim.minuto);
    printf("Desc: %s | Local: %s\n", x.descricao, x.local);
    printf("-------------------------------------------------\n");
}

int verifica_sobreposicao(Evento *v, int n, Evento novo){
    int i;
    int novo_inicio = novo.inicio.hora * 60 + novo.inicio.minuto;
    int novo_fim = novo.fim.hora * 60 + novo.fim.minuto;

    if (novo_fim <= novo_inicio) {
        printf("ERRO LOGICO: Horario final deve ser maior que o inicial!\n");
        return 1; 
    }

    for(i=0; i<n; i++){
        if(compara_data(v[i].data, novo.data) == 0){
            int atual_inicio = v[i].inicio.hora * 60 + v[i].inicio.minuto;
            int atual_fim = v[i].fim.hora * 60 + v[i].fim.minuto;

            if(novo_inicio < atual_fim && novo_fim > atual_inicio){
                return 1; 
            }
        }
    }
    return 0;
}

void ordena_vetor_eventos(Evento *v, int n){
    int i, j;
    for(i=0; i < n-1; i++){
        int i_menor = i;
        for(j=i+1; j < n; j++){
            int cmp_data = compara_data(v[j].data, v[i_menor].data);
            if(cmp_data < 0 || (cmp_data == 0 && compara_horario(v[j].inicio, v[i_menor].inicio) < 0)){
                i_menor = j;
            }
        }
        Evento aux = v[i];
        v[i] = v[i_menor];
        v[i_menor] = aux;
    }
}

int remove_evento(Evento **v, int *n, Data d, Horario h){
    int i, pos = -1;
    for(i=0; i < *n; i++){
        if(compara_data((*v)[i].data, d) == 0 && 
           (*v)[i].inicio.hora == h.hora && 
           (*v)[i].inicio.minuto == h.minuto){
            pos = i;
            break;
        }
    }

    if(pos == -1) return 0; 

    for(i=pos; i < *n - 1; i++){
        (*v)[i] = (*v)[i+1];
    }

    (*n)--;
    if(*n > 0){
        Evento *temp = realloc(*v, sizeof(Evento) * (*n));
        if(temp != NULL) *v = temp;
    } else {
        free(*v);
        *v = NULL;
    }
    return 1; 
}

void salva_arquivo(Evento *v, int n, char *nome_arq){
    FILE *f = fopen(nome_arq, "wt");
    if(f == NULL) {
        printf("ERRO: Nao foi possivel salvar o arquivo.\n");
        return;
    }
    
    fprintf(f, "%d\n", n); 
    int i;
    for(i=0; i<n; i++){
        fprintf(f, "%d %d %d\n", v[i].data.dia, v[i].data.mes, v[i].data.ano);
        fprintf(f, "%d %d\n", v[i].inicio.hora, v[i].inicio.minuto);
        fprintf(f, "%d %d\n", v[i].fim.hora, v[i].fim.minuto);
        fprintf(f, "%s\n", v[i].descricao);
        fprintf(f, "%s\n", v[i].local);
    }
    fclose(f);
}

void carrega_arquivo(Evento **pv, int *pn, char *nome_arq){
    FILE *f = fopen(nome_arq, "rt");
    if(f == NULL){
        *pv = NULL;
        *pn = 0; 
    } else {
        if(fscanf(f, "%d", pn) != 1) *pn = 0;
        
        if(*pn > 0) {
            *pv = malloc(sizeof(Evento) * (*pn));
            if(*pv == NULL) {
                printf("ERRO FATAL: Falha na alocacao de memoria ao carregar.\n");
                exit(1);
            }
            
            int i;
            for(i=0; i < *pn; i++){
                fscanf(f, "%d %d %d", &(*pv)[i].data.dia, &(*pv)[i].data.mes, &(*pv)[i].data.ano);
                fscanf(f, "%d %d", &(*pv)[i].inicio.hora, &(*pv)[i].inicio.minuto);
                fscanf(f, "%d %d", &(*pv)[i].fim.hora, &(*pv)[i].fim.minuto);
                fscanf(f, " %49[^\n]", (*pv)[i].descricao);
                fscanf(f, " %49[^\n]", (*pv)[i].local);
            }
        } else {
            *pv = NULL;
        }
        fclose(f);
    }
}