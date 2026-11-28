#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "interface.h"
#include "relatorio.h"

void gerarRelatorio(struct paciente pacientes[], int totalPacientes, struct atendimento atendimentos[], int totalAtendimentos){
    FILE *arquivo = fopen("relatorio.txt", "a");
      if(arquivo == NULL){
        printf("Erro ao abrir o arquivo!");
            return;
    }
    char data[11];
    printf("Digite a data (DD/MM/AAAA): ");
    if (fgets(data, 11, stdin) == NULL) {
        fclose(arquivo);
        return;
    }
    if (strchr(data, '\n') == NULL) {
        limparBuffer();
    }
    data[strcspn(data,"\r\n")]=0;
    fprintf(arquivo, "\n================================\n");
    fprintf(arquivo, "RELATORIO DE ATENDIMENTOS\n");
    fprintf(arquivo, "Data: %s\n", data);
    fprintf(arquivo, "================================\n");

    // Quantidade de pacientes por setor
    int prioridade1 = 0, prioridade2 = 0, prioridade3 = 0; // Contadores
    for (int i = 0; i<totalPacientes;i++){
        if (pacientes[i].prioridade == EMERGENCIA){
            prioridade1++;
        } else if (pacientes[i].prioridade == URGENTE){
            prioridade2++;
        } else if (pacientes[i].prioridade == POUCO_URGENTE){
            prioridade3++;
        }
    }

    fprintf(arquivo, "Quantidade de pacientes por prioridade:\n");
    fprintf(arquivo, "Emergência: %d\n", prioridade1);
    fprintf(arquivo, "Urgente: %d\n", prioridade2);
    fprintf(arquivo, "Pouco urgente: %d\n", prioridade3);

    // Matriz do setor x turno
    int matriz[4][4] = {0};
    int setor, turno;
    for (int i = 0; i<totalAtendimentos; i++){
        if(atendimentos[i].status == FINALIZADO){
            setor = atendimentos[i].setor;
            turno = atendimentos[i].turno;
            if (setor >= 1 && setor <= 4 && turno >= 1 && turno <= 4) {
                matriz[setor - 1][turno - 1]++;
            }
        }
    }
    fprintf(arquivo, "\nMatriz de setores x turnos:\n");
    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            fprintf(arquivo, "%d\t", matriz[i][j]);
    }
    fprintf(arquivo, "\n");
    }

    // Setor com maior atendimento
    fprintf(arquivo, "\nSetor com maior atendimento:");
    int maior = 0, soma, setorMaior = 0;
    for(int i = 0; i < 4; i++){
        soma = 0;

    for(int j = 0; j < 4; j++){
        soma = soma + matriz[i][j];
            if(soma > maior){
            maior = soma;
            setorMaior = i + 1;
    }
}
    }
    if(setorMaior == CLINICA_GERAL){
    fprintf (arquivo, "Setor com mais atendimentos: Clinica Geral\n");
    }else if(setorMaior == PEDIATRIA){
    fprintf (arquivo, "Setor com mais atendimentos: Pediatria\n");
    }else if(setorMaior == ORTOPEDIA){
    fprintf (arquivo, "Setor com mais atendimentos: Ortopedia\n");
    }else if(setorMaior == SETOR_EMERGENCIA){
    fprintf (arquivo, "Setor com mais atendimentos: Emergencia\n");
     }
    fprintf(arquivo, "Quantidade: %d\n", maior);

    // Média das idades
    float idade, somaIdades = 0, mediaIdades;
    int quantidade = 0;
    for(int i = 0; i < totalAtendimentos; i++){
         if(atendimentos[i].status == FINALIZADO){
            if(atendimentos[i].unidade_idade == MESES){
                idade = atendimentos[i].idade/12.0;
                }else{
            idade = atendimentos[i].idade;
            }
        somaIdades = somaIdades + idade;
        quantidade++;
    }
}
    if(quantidade > 0){
    mediaIdades = somaIdades / quantidade;
    fprintf (arquivo, "Media de idade: %.2f anos\n", mediaIdades);
    }else{
    fprintf(arquivo, "Nenhum atendimento finalizado.\n");
}

    // Média da duração dos atendimentos
    float totalTempo = 0, tempoMedio;
    int quant = 0;
    for(int i = 0; i < totalAtendimentos; i++){
    if(atendimentos[i].status == FINALIZADO){
        totalTempo = totalTempo + atendimentos[i].duracao;
        quant++;
    }
}
    if(quantidade > 0){
    tempoMedio = totalTempo / quant / 60.0f;
    fprintf (arquivo, "\nTempo médio de duração dos atendimentos: %.2f minutos", tempoMedio);
     }else{
        fprintf(arquivo, "\nNão foi possível calcular o tempo médio.\n");
    }

    // Total finalizador e em aguardo
    int contador1=0, contador2=0;
    for (int i = 0; i<totalAtendimentos; i++){
        if(atendimentos[i].status == FINALIZADO){
        contador1++;
        }
    }
    for(int i = 0; i < totalPacientes; i++){
        if(pacientes[i].status == AGUARDANDO){
        contador2++;
        }
    }
    fprintf (arquivo, "\nTotal de atendimentos finalizados: %.2d" , contador1);
    fprintf (arquivo, "\nTotal de atendimentos em aguardo: %.2d" , contador2);

    fclose(arquivo);
}
