#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Evento.h"

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int ler_inteiro(const char *mensagem) {
    int valor;
    int retorno;
    do {
        printf("%s", mensagem);
        retorno = scanf("%d", &valor);
        limpar_buffer();
        if (retorno != 1) {
            printf("\nERRO: Valor invalido. Digite apenas numeros.\n");
        }
    } while (retorno != 1);
    return valor;
}

int main() {
    int n = 0, i, op;
    Evento *v = NULL;
    Evento temp_ev;
    Evento *temp_ptr = NULL;

    carrega_arquivo(&v, &n, "agenda.txt");

    do {
        printf("\n=== AGENDA UDESC ===\n");
        printf("1 - Cadastrar Evento\n");
        printf("2 - Mostrar Todos\n");
        printf("3 - Buscar por Data\n");
        printf("4 - Buscar por Descricao\n");
        printf("5 - Remover Evento\n");
        printf("6 - Sair\n");
        
        op = ler_inteiro("Opcao: ");

        switch(op){
            case 1:
                le_evento(&temp_ev);
                
                if(verifica_sobreposicao(v, n, temp_ev)){
                    printf("\nERRO: Conflito de horario!\n");
                } else {
                    temp_ptr = realloc(v, sizeof(Evento) * (n + 1));
                    if(temp_ptr == NULL) {
                        printf("ERRO CRITICO: Falha ao alocar memoria.\n");
                        break; 
                    }
                    v = temp_ptr;
                    v[n] = temp_ev;
                    n++;
                    ordena_vetor_eventos(v, n);
                    printf("\nEvento cadastrado com sucesso!\n");
                }
                break;

            case 2:
                if(n == 0) printf("\nAgenda vazia.\n");
                else {
                    for(i=0; i<n; i++) mostra_evento(v[i]);
                }
                break;

            case 3:
                {
                    Data d_busca;
                    printf("Buscar data:\n");
                    le_data(&d_busca);
                    int achou = 0;
                    for(i=0; i<n; i++){
                        if(compara_data(v[i].data, d_busca) == 0){
                            mostra_evento(v[i]);
                            achou = 1;
                        }
                    }
                    if(!achou) printf("Nenhum evento nesta data.\n");
                }
                break;

            case 4:
                {
                    char desc_busca[50];
                    printf("Digite a descricao (ou parte dela): ");
                    if(scanf(" %49[^\n]", desc_busca) != 1) {
                        printf("Erro de leitura.\n");
                        limpar_buffer();
                        break;
                    }
                    limpar_buffer();
                    
                    int achou = 0;
                    for(i=0; i<n; i++){
                        if(strstr(v[i].descricao, desc_busca) != NULL){
                            mostra_evento(v[i]);
                            achou = 1;
                        }
                    }
                    if(!achou) printf("Nenhum evento encontrado.\n");
                }
                break;

            case 5:
                {
                    if (n == 0) {
                        printf("\nERRO: Agenda vazia.\n");
                        break;
                    }
                    Data d_rem;
                    Horario h_rem;
                    printf("Para remover, informe:\n");
                    le_data(&d_rem);
                    
                    h_rem.hora = ler_inteiro("Hora de inicio: ");
                    h_rem.minuto = ler_inteiro("Minuto de inicio: ");

                    if(remove_evento(&v, &n, d_rem, h_rem)){
                        printf("Evento removido!\n");
                    } else {
                        printf("Evento nao encontrado.\n");
                    }
                }
                break;
            
            case 6:
                break;

            default:
                printf("\nERRO: Opcao invalida.\n");
        }

    } while(op != 6);

    salva_arquivo(v, n, "agenda.txt");
    if(v != NULL) free(v);
    
    return 0;
}