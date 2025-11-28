#ifndef EVENTO_H
#define EVENTO_H

#include "Data.h"

typedef struct {
    Data data;          // [cite: 27]
    Horario inicio;     // [cite: 28]
    Horario fim;        // [cite: 29]
    char descricao[51]; // [cite: 30]
    char local[51];     // [cite: 31]
} Evento;

void le_evento(Evento *p);
void mostra_evento(Evento x);
void ordena_vetor_eventos(Evento *v, int n); // [cite: 37]
void salva_arquivo(Evento *v, int n, char *nome_arq); // [cite: 91]
void carrega_arquivo(Evento **pv, int *pn, char *nome_arq); // [cite: 32]

// Novas funções específicas do Trabalho 2
int verifica_sobreposicao(Evento *v, int n, Evento novo); // 
int remove_evento(Evento **v, int *n, Data d, Horario h); // [cite: 45]

#endif