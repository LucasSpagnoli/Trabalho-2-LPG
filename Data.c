#include "Data.h"
#include <stdio.h>

void mostra_data(Data x){
    printf("%02d/%02d/%d", x.dia, x.mes, x.ano);
}

void le_data(Data *p){
    printf("Digite o dia: ");
    scanf("%d", &p->dia);
    printf("Digite o mes: ");
    scanf("%d", &p->mes);
    printf("Digite o ano: ");
    scanf("%d", &p->ano);
}

// Retorna >0 se a>b, <0 se a<b, 0 se iguais
int compara_data(Data a, Data b){
    if(a.ano != b.ano) return a.ano - b.ano;
    if(a.mes != b.mes) return a.mes - b.mes;
    return a.dia - b.dia;
}

// Retorna >0 se a>b, <0 se a<b, 0 se iguais
int compara_horario(Horario a, Horario b){
    if (a.hora != b.hora) return a.hora - b.hora;
    return a.minuto - b.minuto;
}