#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Evento.h" // Inclui nosso novo header

// Função auxiliar para imprimir strings sem quebra de linha do buffer
void print_menu(char *str){ printf("%s", str); }

int main() {
    int n = 0, i, op;
    Evento *v = NULL;
    Evento temp_ev; // Variável temporária para leitura

    carrega_arquivo(&v, &n, "agenda.txt"); // [cite: 32]

    do {
        printf("\n=== AGENDA UDESC ===\n");
        printf("1 - Cadastrar Evento\n");
        printf("2 - Mostrar Todos\n");
        printf("3 - Buscar por Data\n");
        printf("4 - Buscar por Descricao\n");
        printf("5 - Remover Evento\n");
        printf("6 - Sair\n"); // [cite: 91]
        printf("Opcao: ");
        scanf("%d", &op);

        switch(op){
            case 1:
                le_evento(&temp_ev); // Lê num temporário primeiro
                
                // Valida colisão antes de alocar 
                if(verifica_sobreposicao(v, n, temp_ev)){
                    printf("\nERRO: Conflito de horario!\n");
                } else {
                    n++;
                    v = realloc(v, sizeof(Evento) * n); // [cite: 23, 36]
                    if(v == NULL) { printf("Erro memoria"); exit(1); }
                    
                    v[n-1] = temp_ev; // Copia para o vetor
                    ordena_vetor_eventos(v, n); // Ordena [cite: 37]
                    printf("\nEvento cadastrado com sucesso!\n");
                }
                break;

            case 2: // [cite: 39]
                if(n == 0) printf("\nAgenda vazia.\n");
                else {
                    for(i=0; i<n; i++) mostra_evento(v[i]);
                }
                break;

            case 3: // [cite: 40]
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

            case 4: // [cite: 41, 42]
                {
                    char desc_busca[50];
                    printf("Digite a descricao (ou parte dela): ");
                    scanf(" %[^\n]", desc_busca);
                    int achou = 0;
                    for(i=0; i<n; i++){
                        // strstr verifica se 'desc_busca' está contido na descricao
                        if(strstr(v[i].descricao, desc_busca) != NULL){
                            mostra_evento(v[i]);
                            achou = 1;
                        }
                    }
                    if(!achou) printf("Nenhum evento encontrado.\n");
                }
                break;

            case 5: // [cite: 45]
                {
                    Data d_rem;
                    Horario h_rem;
                    printf("Para remover, informe:\n");
                    le_data(&d_rem);
                    printf("Hora de inicio: ");
                    scanf("%d", &h_rem.hora); // Simplificado
                    printf("Minuto de inicio: ");
                    scanf("%d", &h_rem.minuto);

                    if(remove_evento(&v, &n, d_rem, h_rem)){
                        printf("Evento removido!\n");
                    } else {
                        printf("Evento nao encontrado.\n");
                    }
                }
                break;
        }

    } while(op != 6);

    salva_arquivo(v, n, "agenda.txt"); // [cite: 91]
    if(v != NULL) free(v); // [cite: 96]
    
    return 0;
}