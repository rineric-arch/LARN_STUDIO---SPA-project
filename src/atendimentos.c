#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "estruturas.h"
#include "pacientes.h"
#include "atendimentos.h"
#include "interface.h"

void gerenciarAtendimento(void)
{
  int opcaogenatendimento;
  do
    {
        limparTela();
        printf(
        "1.iniciar Atendimento\n"
        "2.Finalizar Atendimento\n"
        "3.Historico de Atendimento\n"
        "0.Retornar ao menu\n"
              );
        opcaogenatendimento = lerInteiroValido("Escolha: ", 0, 3);
        switch (opcaogenatendimento)
        {
        case 1:
                iniciarAtendimento();
                pausarTela();
            break;
        case 2:
                finalizarAtendimento();
                pausarTela();
            break;
        case 3:
             historicodeAtendimento();
                pausarTela();
            break;
        case 0:
            break;
        default:
            printf("opção invalida\n");
            pausarTela();
            break;
        }

    } while (opcaogenatendimento !=0);
}

void iniciarAtendimento(void){
  int setor;
  int i;
  int indice_primeiro=-1;
  printf("INICIANDO ATENDIMENTO\n");

  printf("[1]Clínica Geral \n [2]Pediatria \n [3]Ortorpedia \n [4]Emergência");
  printf("Digite o setor do paciente:\n");
  setor = lerInteiroValido("Setor (0 para voltar): ", 0, 4);
  if (setor == 0) return;


  for(i=0;i<totalPacientes;i++){
    if(pacientes[i].setor==setor && pacientes[i].status==EM_ATENDIMENTO){
        printf("Existe um paciente sendo atendido nesse setor, aguarde a finalização do atendimento.\n");
        printf("Paciente %s\n", pacientes[i].nome);
        return;
    }
  }
  for(i=0;i<totalPacientes;i++){
    if(pacientes[i].setor==setor && pacientes[i].status == AGUARDANDO){
        if(indice_primeiro == -1 || vemAntes(i, indice_primeiro)){
            indice_primeiro=i;
        }
    }
  }
  if(indice_primeiro==-1){
    printf("Não existem pacientes aguardando na fila de espera desse setor\n");
    return;
  }

  const char *nomeSetor = "Nao informado";
  if (setor == CLINICA_GERAL)
  {
      nomeSetor = "Clinica geral";
  }
  else if (setor == PEDIATRIA)
  {
      nomeSetor = "Pediatria";
  }
  else if (setor == ORTOPEDIA)
  {
      nomeSetor = "Ortopedia";
  }
  else if (setor == SETOR_EMERGENCIA)
  {
      nomeSetor = "Emergencia";
  }
  printf("Chamando paciente %s para atendimento em %s\n", pacientes[indice_primeiro].nome, nomeSetor);
  int turno = lerInteiroValido("Turno (1-Manha; 2-Tarde; 3-Noite; 4-Madrugada; 0-Cancelar): ", 0, 4);
  if (turno == 0) return;

  if(totalAtendimentos==capacidadeAtendimentos){
    int novaCapacidade;
    if(capacidadeAtendimentos==0)
        novaCapacidade=10;
    else
        novaCapacidade=capacidadeAtendimentos * 2;
    struct atendimento *temporario = realloc(atendimentos, novaCapacidade * sizeof(struct atendimento));
    if (temporario == NULL) {
        printf("Erro ao reservar memoria.\n");
        return;
    }
    atendimentos=temporario;
    capacidadeAtendimentos=novaCapacidade;
  }
  pacientes[indice_primeiro].status=EM_ATENDIMENTO;
    atendimentos[totalAtendimentos].codigo=totalAtendimentos+1;
    strcpy(atendimentos[totalAtendimentos].codigo_paciente,pacientes[indice_primeiro].codigo_paciente);
    atendimentos[totalAtendimentos].idade=pacientes[indice_primeiro].idade;
    atendimentos[totalAtendimentos].unidade_idade=pacientes[indice_primeiro].unidade_idade;
    strcpy(atendimentos[totalAtendimentos].sintomas,pacientes[indice_primeiro].sintomas);
    atendimentos[totalAtendimentos].setor=setor;
    atendimentos[totalAtendimentos].classificacao=pacientes[indice_primeiro].classificacao;

    time_t agora=time(NULL);
    struct tm *d=localtime(&agora);
    if (d == NULL) {
        pacientes[indice_primeiro].status=AGUARDANDO;
        printf("Erro ao obter data.\n");
        return;
    }
    strftime(atendimentos[totalAtendimentos].data, sizeof atendimentos[totalAtendimentos].data, "%d/%m/%Y", d);

    atendimentos[totalAtendimentos].prioridade=pacientes[indice_primeiro].prioridade;
    atendimentos[totalAtendimentos].turno=turno;
    atendimentos[totalAtendimentos].inicio = time(NULL);
    atendimentos[totalAtendimentos].fim=0;
    atendimentos[totalAtendimentos].duracao=0;
    atendimentos[totalAtendimentos].status=EM_ANDAMENTO;//1=em atendimento

    printf("Ficha criada! codigo do atendimento: %d\n", atendimentos[totalAtendimentos].codigo);
    printf("Data: %s\n", atendimentos[totalAtendimentos].data);

    totalAtendimentos++;
}
void finalizarAtendimento(void)
{
    char codigodg[15];
    int temAtendimento = 0, cpfEncontrado = 0;
    for (int i = 0; i < totalAtendimentos; i++)
    {   
        
        if (atendimentos[i].status == EM_ANDAMENTO)
        {
            for (int j = 0; j < totalPacientes; j++)
            {
                
              if ( strcmp(atendimentos[i].codigo_paciente, pacientes[j].codigo_paciente) == 0)
              {
        const char *nomeSetor = "Nao informado";
        if (atendimentos[i].setor == CLINICA_GERAL)
        {
            nomeSetor = "Clinica geral";
        }
        else if (atendimentos[i].setor == PEDIATRIA)
        {
            nomeSetor = "Pediatria";
        }
        else if (atendimentos[i].setor == ORTOPEDIA)
        {
            nomeSetor = "Ortopedia";
        }
        else if (atendimentos[i].setor == SETOR_EMERGENCIA)
        {
            nomeSetor = "Emergencia";
        }
        const char *nomeClassificacao = "Nao informado";
        if (atendimentos[i].classificacao == EMERGENCIA)
        {
            nomeClassificacao = "Vermelha (Emergencia)";
        }
        else if (atendimentos[i].classificacao == URGENTE)
        {
            nomeClassificacao = "Amarela (Urgente)";
        }
        else if (atendimentos[i].classificacao == POUCO_URGENTE)
        {
            nomeClassificacao = "Verde (Pouco urgente)";
        }
        const char *nomePrioridade = "Nao informado";
        if (atendimentos[i].prioridade == EMERGENCIA)
        {
            nomePrioridade = "Emergencia";
        }
        else if (atendimentos[i].prioridade == URGENTE)
        {
            nomePrioridade = "Urgente";
        }
        else if (atendimentos[i].prioridade == POUCO_URGENTE)
        {
            nomePrioridade = "Pouco urgente";
        }
        const char *nomeStatus = "Nao informado";
        if (pacientes[j].status == AGUARDANDO)
        {
            nomeStatus = "Aguardando atendimento";
        }
        else if (pacientes[j].status == EM_ATENDIMENTO)
        {
            nomeStatus = "Em atendimento";
        }
        else if (pacientes[j].status == ATENDIDO)
        {
            nomeStatus = "Atendido";
        }
               const char *unidade = "anos";
        if (pacientes[j].unidade_idade == MESES)
        {
            unidade = "meses";
        } 
        printf("pacientes em atendimento:\n");
               printf(
            "\n----------------------------\n"
            "Nome: %s\n"
            "Codigo/CPF: %s\n"
            "Idade: %d (%s)\n"
            "Sintomas: %s\n"
            "Setor: %s\n"
            "Classificacao: %s\n"
            "Prioridade: %s\n"
            "Ordem de chegada: %d\n"
            "Status: %s\n",
            pacientes[j].nome,
            pacientes[j].codigo_paciente,
            pacientes[j].idade,
            unidade,
            pacientes[j].sintomas,
            nomeSetor,
            nomeClassificacao,
            nomePrioridade,
            pacientes[j].ordem_chegada,
            nomeStatus
               );
               temAtendimento = 1;
              }
               
            }
            
        }
        
    }
                if (temAtendimento == 0)
               {
                 printf("Nao ha pacientes em atendimento no momento.\n");
                return;
               }

    printf("Digite o CPF para finalizar o atendimento ou 0 para voltar: ");
   
    char entradaCPF[64];
    if (fgets(entradaCPF, sizeof entradaCPF, stdin) == NULL)
    {
        printf("Nao foi possivel ler o CPF.\n");
        return;
    }
    if (strchr(entradaCPF, '\n') == NULL && !feof(stdin))
    {
        limparBuffer();
        printf("CPF muito longo.\n");
        return;
    }
    entradaCPF[strcspn(entradaCPF, "\r\n")] = 0;
    if (strcmp(entradaCPF, "0") == 0)
    {
        printf("Finalizacao cancelada.\n");
        return;
    }
    if (strlen(entradaCPF) != 11)
    {
        printf("Digite um CPF com 11 numeros ou 0 para voltar.\n");
        return;
    }
    for (int i = 0; i < 11; i++)
    {
        if (entradaCPF[i] < '0' || entradaCPF[i] > '9')
        {
            printf("CPF deve conter somente numeros.\n");
            return;
        }
    }
    strcpy(codigodg, entradaCPF);
   for (int d = 0; d < totalAtendimentos ; d++)
   { 
    int horas = 0, minutosTotais = 0;
    if (strcmp(codigodg, atendimentos[d].codigo_paciente) == 0 && atendimentos[d].status == EM_ANDAMENTO)
    {   cpfEncontrado = 1;
        atendimentos[d].fim = time(NULL);
        double segundosTotais = difftime(atendimentos[d].fim, atendimentos[d].inicio);
        atendimentos[d].duracao = (int)segundosTotais;
        minutosTotais = segundosTotais / 60;
        horas = minutosTotais / 60; 
        int minutosRestantes = minutosTotais - horas * 60;
        int segundosRestantes = segundosTotais - minutosTotais * 60;
        char horarioFinal[9];

            struct tm *horario = localtime(&atendimentos[d].fim);

        if (horario != NULL)
             {
                strftime(horarioFinal, sizeof(horarioFinal), "%H:%M:%S", horario);
             }

         atendimentos[d].status = FINALIZADO;

for (int j = 0; j < totalPacientes; j++)
    {
     if (strcmp(pacientes[j].codigo_paciente,
               atendimentos[d].codigo_paciente) == 0)
                {
                     pacientes[j].status = ATENDIDO;
                     
                }
                
    }

            if (horario != NULL)
                 {
                    printf("Horario final do atendimento: %s\n", horarioFinal);
                 }
            else
            {
                printf("Nao foi possivel exibir o horario final.\n");
            }
            printf("Tempo total do atendimento: %02d:%02d:%02d\n", horas, minutosRestantes, segundosRestantes);
            printf("Atendimento finalizado com sucesso.");
            break;
    }
        
   }
   if (cpfEncontrado == 0)
    {
    printf("CPF nao corresponde a nenhum paciente em atendimento.\n");
}
    
}
void historicodeAtendimento(void){
    char cpf[15];
    int contador = 0;
    char entrada[64];
    printf("Digite o CPF do paciente ou 0 para voltar: ");
    if (fgets(entrada, sizeof entrada, stdin) == NULL) return;
    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        limparBuffer();
        printf("CPF muito longo.\n");
        return;
    }
    entrada[strcspn(entrada, "\r\n")] = 0;
    if (strcmp(entrada, "0") == 0) return;
    if (strlen(entrada) != 11)
    {
        printf("CPF deve possuir 11 numeros.\n");
        return;
    }
    for (int i = 0; i < 11; i++)
    {
        if (entrada[i] < '0' || entrada[i] > '9')
        {
            printf("CPF deve conter somente numeros.\n");
            return;
        }
    }
    strcpy(cpf, entrada);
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
                const char *nomeSetor = "Nao informado";
                if (atendimentos[i].setor == CLINICA_GERAL) nomeSetor = "Clinica geral";
                else if (atendimentos[i].setor == PEDIATRIA) nomeSetor = "Pediatria";
                else if (atendimentos[i].setor == ORTOPEDIA) nomeSetor = "Ortopedia";
                else if (atendimentos[i].setor == SETOR_EMERGENCIA) nomeSetor = "Emergencia";
                const char *nomeClassificacao = "Nao informado";
                if (atendimentos[i].classificacao == EMERGENCIA) nomeClassificacao = "Vermelha (Emergencia)";
                else if (atendimentos[i].classificacao == URGENTE) nomeClassificacao = "Amarela (Urgente)";
                else if (atendimentos[i].classificacao == POUCO_URGENTE) nomeClassificacao = "Verde (Pouco urgente)";
                const char *nomePrioridade = "Nao informado";
                if (atendimentos[i].prioridade == EMERGENCIA) nomePrioridade = "Emergencia";
                else if (atendimentos[i].prioridade == URGENTE) nomePrioridade = "Urgente";
                else if (atendimentos[i].prioridade == POUCO_URGENTE) nomePrioridade = "Pouco urgente";
                const char *nomeTurno = "Nao informado";
                if (atendimentos[i].turno == MANHA) nomeTurno = "Manha";
                else if (atendimentos[i].turno == TARDE) nomeTurno = "Tarde";
                else if (atendimentos[i].turno == NOITE) nomeTurno = "Noite";
                else if (atendimentos[i].turno == MADRUGADA) nomeTurno = "Madrugada";
                printf("Setor: %s\n", nomeSetor);
                printf("Classificação: %s\n", nomeClassificacao);
                printf("Prioridade: %s\n", nomePrioridade);
                printf("Turno: %s\n", nomeTurno);
                int minutosTotais = atendimentos[i].duracao / 60;
                int horas = minutosTotais / 60;
                int minutos = minutosTotais - horas * 60;
                int segundos = atendimentos[i].duracao - minutosTotais * 60;
                printf("Duracao: %02d:%02d:%02d\n", horas, minutos, segundos);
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
