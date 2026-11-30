#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "interface.h"
#include "relatorio.h"

void gerarRelatorio(struct paciente pacientes[], int totalPacientes, struct atendimento atendimentos[], int totalAtendimentos)
{
    char data[64];
    printf("Digite a data dos atendimentos (DD/MM/AAAA; 0 para cancelar): ");
    if (fgets(data, sizeof data, stdin) == NULL) return;
    if (strchr(data, '\n') == NULL && !feof(stdin))
    {
        limparBuffer();
        printf("Data invalida. Use DD/MM/AAAA.\n");
        return;
    }
    data[strcspn(data, "\r\n")] = 0;
    if (strcmp(data, "0") == 0) return;

    int dataValida = 1;
    if (strlen(data) != 10) dataValida = 0;
    else
    {
        for (int i = 0; i < 10; i++)
        {
            if (i == 2 || i == 5)
            {
                if (data[i] != '/') dataValida = 0;
            }
            else if (data[i] < '0' || data[i] > '9') dataValida = 0;
        }
    }
    if (!dataValida)
    {
        printf("Data invalida. Use DD/MM/AAAA.\n");
        return;
    }
    int dia, mes, ano;
    if (sscanf(data, "%d/%d/%d", &dia, &mes, &ano) != 3) return;
    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0)) diasMes[1] = 29;
    if (ano < 1 || mes < 1 || mes > 12 || dia < 1) dataValida = 0;
    else if (dia > diasMes[mes - 1]) dataValida = 0;
    if (!dataValida)
    {
        printf("Data inexistente no calendario.\n");
        return;
    }

    int prioridade1 = 0, prioridade2 = 0, prioridade3 = 0;
    int matriz[4][4] = {0};
    int totaisSetor[4] = {0};
    int quantidade = 0, finalizados = 0, emAndamento = 0, aguardando = 0;
    double somaIdades = 0, totalTempo = 0;
    for (int i = 0; i < totalAtendimentos; i++)
    {
        if (strcmp(atendimentos[i].data, data) == 0)
        {
            quantidade++;
            if (atendimentos[i].prioridade == EMERGENCIA) prioridade1++;
            else if (atendimentos[i].prioridade == URGENTE) prioridade2++;
            else if (atendimentos[i].prioridade == POUCO_URGENTE) prioridade3++;

            if (atendimentos[i].status == EM_ANDAMENTO) emAndamento++;
            if (atendimentos[i].status == FINALIZADO)
            {
                finalizados++;
                double idade = atendimentos[i].idade;
                if (atendimentos[i].unidade_idade == MESES) idade = idade / 12.0;
                somaIdades = somaIdades + idade;
                totalTempo = totalTempo + atendimentos[i].duracao;
                int setor = atendimentos[i].setor;
                int turno = atendimentos[i].turno;
                if (setor >= 1 && setor <= 4)
                {
                    totaisSetor[setor - 1]++;
                    if (turno >= 1 && turno <= 4) matriz[setor - 1][turno - 1]++;
                }
            }
        }
    }
    for (int i = 0; i < totalPacientes; i++)
    {
        if (pacientes[i].status == AGUARDANDO) aguardando++;
    }

    FILE *arquivo = fopen("relatorio.txt", "a");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir relatorio.txt para gravacao.\n");
        return;
    }
    fprintf(arquivo, "\n================================\n");
    fprintf(arquivo, "RELATORIO DE ATENDIMENTOS\n");
    fprintf(arquivo, "Data de inicio dos atendimentos: %s\n", data);
    fprintf(arquivo, "================================\n");
    fprintf(arquivo, "Atendimentos iniciados nessa data: %d\n", quantidade);
    fprintf(arquivo, "Finalizados: %d\nEm andamento: %d\n", finalizados, emAndamento);
    fprintf(arquivo, "\nAtendimentos da data por prioridade (inclui em andamento):\n");
    fprintf(arquivo, "Emergencia: %d\nUrgente: %d\nPouco urgente: %d\n",
            prioridade1, prioridade2, prioridade3);

    const char *nomesSetor[4] = {"Clinica geral", "Pediatria", "Ortopedia", "Emergencia"};
    fprintf(arquivo, "\nAtendimentos finalizados por setor e turno:\n");
    fprintf(arquivo, "%-16s %7s %7s %7s %10s\n", "Setor", "Manha", "Tarde", "Noite", "Madrugada");
    for (int i = 0; i < 4; i++)
    {
        fprintf(arquivo, "%-16s %7d %7d %7d %10d\n", nomesSetor[i],
                matriz[i][0], matriz[i][1], matriz[i][2], matriz[i][3]);
    }
    int maior = 0;
    for (int i = 0; i < 4; i++)
    {
        if (totaisSetor[i] > maior) maior = totaisSetor[i];
    }
    if (maior == 0) fprintf(arquivo, "\nSetor com mais atendimentos: sem atendimentos finalizados na data.\n");
    else
    {
        fprintf(arquivo, "\nSetor(es) com mais atendimentos finalizados:\n");
        for (int i = 0; i < 4; i++)
        {
            if (totaisSetor[i] == maior) fprintf(arquivo, "%s: %d\n", nomesSetor[i], maior);
        }
    }
    if (finalizados > 0)
    {
        fprintf(arquivo, "\nMedia de idade nos atendimentos finalizados: %.2f anos\n", somaIdades / finalizados);
        fprintf(arquivo, "Tempo medio dos atendimentos finalizados: %.2f minutos\n", totalTempo / finalizados / 60.0);
    }
    else fprintf(arquivo, "\nMedias de idade e duracao: indisponiveis, nenhum atendimento finalizado na data.\n");

    fprintf(arquivo, "\nSituacao atual da fila (independente da data consultada):\n");
    fprintf(arquivo, "Pacientes aguardando atendimento agora: %d\n", aguardando);
    fprintf(arquivo, "\nFichas dos atendimentos iniciados na data:\n");
    if (quantidade == 0) fprintf(arquivo, "Nenhum atendimento iniciado na data informada.\n");
    for (int i = 0; i < totalAtendimentos; i++)
    {
        if (strcmp(atendimentos[i].data, data) == 0)
        {
            const char *situacao = "Nao informado";
            if (atendimentos[i].status == FINALIZADO) situacao = "Finalizado";
            else if (atendimentos[i].status == EM_ANDAMENTO) situacao = "Em andamento";
            fprintf(arquivo, "Ficha: %s | CPF: %s | Data: %s | Status: %s\n",
                    atendimentos[i].ficha, atendimentos[i].codigo_paciente, atendimentos[i].data, situacao);
        }
    }
    int erroGravacao = ferror(arquivo);
    int erroFechamento = fclose(arquivo);
    if (erroGravacao || erroFechamento != 0)
    {
        printf("Erro ao gravar relatorio.txt. O relatorio pode estar incompleto.\n");
        return;
    }
    printf("Relatorio salvo com sucesso em relatorio.txt\n");
}
