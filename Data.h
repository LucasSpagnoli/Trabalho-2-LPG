#ifndef DATA_H
#define DATA_H

typedef struct {
    int dia, mes, ano;
} Data;

typedef struct {
    int hora, minuto;
} Horario;

void mostra_data(Data x);
void le_data(Data *p);
int compara_data(Data a, Data b);
int compara_horario(Horario a, Horario b); // Nova função auxiliar

#endif