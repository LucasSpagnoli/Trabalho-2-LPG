#include "Data.h"
#include <stdio.h>

static void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void mostra_data(Data x){
    printf("%02d/%02d/%d", x.dia, x.mes, x.ano);
}

void le_data(Data *p){
    while(1){
        printf("Digite o dia: ");
        if(scanf("%d", &p->dia) == 1){
            if(p->dia >= 1 && p->dia <= 31) break;
            printf("ERRO: Dia invalido (1-31).\n");
        } else {
            printf("ERRO: Digite apenas numeros.\n");
            limpar_buffer();
        }
    }

    while(1){
        printf("Digite o mes: ");
        if(scanf("%d", &p->mes) == 1){
            if(p->mes >= 1 && p->mes <= 12) break;
            printf("ERRO: Mes invalido (1-12).\n");
        } else {
            printf("ERRO: Digite apenas numeros.\n");
            limpar_buffer();
        }
    }

    while(1){
        printf("Digite o ano: ");
        if(scanf("%d", &p->ano) == 1){
            if(p->ano >= 1900 && p->ano <= 2100) break;
            printf("ERRO: Ano invalido (1900-2100).\n");
        } else {
            printf("ERRO: Digite apenas numeros.\n");
            limpar_buffer();
        }
    }
}

int compara_data(Data a, Data b){
    if(a.ano != b.ano) return a.ano - b.ano;
    if(a.mes != b.mes) return a.mes - b.mes;
    return a.dia - b.dia;
}

int compara_horario(Horario a, Horario b){
    if (a.hora != b.hora) return a.hora - b.hora;
    return a.minuto - b.minuto;
}