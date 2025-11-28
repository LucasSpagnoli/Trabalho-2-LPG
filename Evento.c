#include "Evento.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void le_evento(Evento *p){
    printf("\n--- Novo Evento ---\n");
    le_data(&p->data); // Reutiliza função do Data.c
    
    printf("Horario Inicio (hh mm): ");
    scanf("%d %d", &p->inicio.hora, &p->inicio.minuto);
    
    printf("Horario Fim (hh mm): ");
    scanf("%d %d", &p->fim.hora, &p->fim.minuto);
    
    printf("Descricao: ");
    scanf(" %[^\n]", p->descricao); // Lê string com espaços
    
    printf("Local: ");
    scanf(" %[^\n]", p->local);
}

void mostra_evento(Evento x){
    printf("Data: ");
    mostra_data(x.data);
    printf(" | %02d:%02d as %02d:%02d\n", x.inicio.hora, x.inicio.minuto, x.fim.hora, x.fim.minuto);
    printf("Desc: %s | Local: %s\n", x.descricao, x.local);
    printf("-------------------------------------------------\n");
}

// Verifica colisão: Retorna 1 se houver sobreposição, 0 se livre 
int verifica_sobreposicao(Evento *v, int n, Evento novo){
    int i;
    int novo_inicio = novo.inicio.hora * 60 + novo.inicio.minuto;
    int novo_fim = novo.fim.hora * 60 + novo.fim.minuto;

    if (novo_fim <= novo_inicio) {
        printf("Erro: Horario final deve ser maior que o inicial!\n");
        return 1; // Erro lógico conta como impedimento
    }

    for(i=0; i<n; i++){
        // Só verifica se for no mesmo dia
        if(compara_data(v[i].data, novo.data) == 0){
            int atual_inicio = v[i].inicio.hora * 60 + v[i].inicio.minuto;
            int atual_fim = v[i].fim.hora * 60 + v[i].fim.minuto;

            // Lógica de intersecção
            if(novo_inicio < atual_fim && novo_fim > atual_inicio){
                return 1; // Colidiu
            }
        }
    }
    return 0;
}

// Ordena por Data e depois por Horário [cite: 37]
void ordena_vetor_eventos(Evento *v, int n){
    int i, j;
    for(i=0; i < n-1; i++){
        int i_menor = i;
        for(j=i+1; j < n; j++){
            int cmp_data = compara_data(v[j].data, v[i_menor].data);
            // Se data for menor OU (data igual E hora menor)
            if(cmp_data < 0 || (cmp_data == 0 && compara_horario(v[j].inicio, v[i_menor].inicio) < 0)){
                i_menor = j;
            }
        }
        Evento aux = v[i];
        v[i] = v[i_menor];
        v[i_menor] = aux;
    }
}

// Remove evento, desloca vetor e realoca [cite: 45, 46, 47, 48, 49]
int remove_evento(Evento **v, int *n, Data d, Horario h){
    int i, pos = -1;
    // 1. Achar o índice
    for(i=0; i < *n; i++){
        if(compara_data((*v)[i].data, d) == 0 && 
           (*v)[i].inicio.hora == h.hora && 
           (*v)[i].inicio.minuto == h.minuto){
            pos = i;
            break;
        }
    }

    if(pos == -1) return 0; // Não achou

    // 2. Deslocar para esquerda (sobrescrever)
    for(i=pos; i < *n - 1; i++){
        (*v)[i] = (*v)[i+1];
    }

    // 3. Decrementar e Realocar
    (*n)--;
    if(*n > 0){
        *v = realloc(*v, sizeof(Evento) * (*n));
    } else {
        free(*v);
        *v = NULL;
    }
    return 1; // Sucesso
}

void salva_arquivo(Evento *v, int n, char *nome_arq){
    FILE *f = fopen(nome_arq, "wt");
    if(f == NULL) return;
    
    fprintf(f, "%d\n", n); // Salva quantidade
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
        *pn = 0; // [cite: 33]
    } else {
        fscanf(f, "%d", pn);
        *pv = malloc(sizeof(Evento) * (*pn)); // [cite: 32]
        
        int i;
        for(i=0; i < *pn; i++){
            fscanf(f, "%d %d %d", &(*pv)[i].data.dia, &(*pv)[i].data.mes, &(*pv)[i].data.ano);
            fscanf(f, "%d %d", &(*pv)[i].inicio.hora, &(*pv)[i].inicio.minuto);
            fscanf(f, "%d %d", &(*pv)[i].fim.hora, &(*pv)[i].fim.minuto);
            fscanf(f, " %[^\n]", (*pv)[i].descricao);
            fscanf(f, " %[^\n]", (*pv)[i].local);
        }
        fclose(f);
    }
}