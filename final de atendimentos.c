#include "estruturas.h"

void finalizarAtendimento(struct Paciente pacientes[], int totalPacientes, struct Atendimento atendimentos[], int totalAtendimentos){
    int codigo, duracao;
        printf("Digite o código do atendimento:");
    int resultado = scanf("%d", &codigo);
        if(resultado != 1){
            printf("Código invalido!");
            return;
}
    limparBuffer();
    for(int i = 0; i < totalAtendimentos; i++){
        if(atendimentos[i].codigo == codigo){
            if(atendimentos[i].status == EM_ANDAMENTO){
                printf("Digite a duração em minutos:");
                if(scanf("%d", &duracao) != 1 || duracao <= 0){
                    limparBuffer();
                    printf("Duração invalida!\n");
                    return;
                }
                limparBuffer();
                for(int j = 0; j < totalPacientes; j++){
                    if(strcmp(pacientes[j].codigo_paciente,
                              atendimentos[i].codigo_paciente) == 0){
                        atendimentos[i].duracao = duracao;
                        atendimentos[i].status = FINALIZADO;
                        pacientes[j].status = ATENDIDO;
                        printf("Atendimento finalizado com sucesso!\n");
                        return;
                    }
                }
                printf("Paciente não encontrado!\n");
                return;
            }else{
                printf("Atendimento ja finalizado!\n");
                return;
            }
        }
    }
    printf("Atendimento não encontrado!\n");
}


void gerarHistorico(const struct Atendimento atendimentos[], int totalAtendimentos){
    char cpf[15];
    int contador = 0;
    printf("Digite o CPF do paciente:");
        scanf("%14s", cpf);
            limparBuffer();
    for(int i = 0; i < totalAtendimentos; i++){
        if(strcmp(atendimentos[i].codigo_paciente, cpf) == 0){
            if(atendimentos[i].status == FINALIZADO){

                printf("\n----- HISTORICO DE ATENDIMENTO -----\n");
                printf("Código: %d\n", atendimentos[i].codigo);
                printf("CPF: %s\n", atendimentos[i].codigo_paciente);
                printf("Data: %s\n", atendimentos[i].data);

                if(atendimentos[i].unidade_idade == MESES){
                    printf("Idade: %d meses\n", atendimentos[i].idade);
                }else{
                    printf("Idade: %d anos\n", atendimentos[i].idade);
                }

                printf("Sintomas: %s\n", atendimentos[i].sintomas);
                printf("Setor: %d\n", atendimentos[i].setor);
                printf("Classificação: %d\n", atendimentos[i].classificacao);
                printf("Prioridade: %d\n", atendimentos[i].prioridade);
                printf("Turno: %d\n", atendimentos[i].turno);
                printf("Duração: %d minutos\n", atendimentos[i].duracao);
                printf("Status: Finalizado\n");
                contador++;
            }
        }
    }

    if(contador == 0){
        printf("Nenhum atendimento anterior encontrado!\n");
    }else{
        printf("\nTotal de consultas anteriores: %d\n", contador);
    }
}