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
  setor = lerInteiroValido("Setor: ", 1, 4);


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

  printf("Chamando paciente %s para atendimento no setor %d\n", pacientes[indice_primeiro].nome,setor);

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
    atendimentos[totalAtendimentos].turno=lerInteiroValido("Turno (1-Manha, 2-Tarde, 3-Noite, 4-Madrugada): ", 1, 4);
    atendimentos[totalAtendimentos].inicio = time(NULL);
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
            "Setor: %d\n"
            "Classificacao: %d\n"
            "Prioridade: %d\n"
            "Ordem de chegada: %d\n"
            "Status: %d\n",
            pacientes[j].nome,
            pacientes[j].codigo_paciente,
            pacientes[j].idade,
            unidade,
            pacientes[j].sintomas,
            pacientes[j].setor,
            pacientes[j].classificacao,
            pacientes[j].prioridade,
            pacientes[j].ordem_chegada,
            pacientes[j].status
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
   
  if (scanf("%14s", codigodg) != 1)
         {
          printf("Nao foi possivel ler o CPF.\n");
           return;
         }

   limparBuffer();
   if (strcmp(codigodg, "0") == 0)
   {
       printf("Finalizacao cancelada.\n");
       return;
   }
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
            printf("tempo total do atendimento: %d:%d:%d\n", horas, minutosRestantes, segundosRestantes);
            printf("Atendimento finalizado com sucesso.");
            break;
    }
        
   }
   if (cpfEncontrado == 0)
    {
    printf("CPF nao corresponde a nenhum paciente em atendimento.\n");
}
    
}
void historicodeAtendimento(void)
{
    printf("Historico ainda nao implementado.\n");
}
