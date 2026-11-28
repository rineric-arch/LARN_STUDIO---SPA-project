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
    atendimentos[totalAtendimentos].duracao=0;
    atendimentos[totalAtendimentos].status=EM_ANDAMENTO;//1=em atendimento

    printf("Ficha criada! codigo do atendimento: %d\n", atendimentos[totalAtendimentos].codigo);
    printf("Data: %s\n", atendimentos[totalAtendimentos].data);

    totalAtendimentos++;
}
void finalizarAtendimento(void)
{
    printf("Finalizacao ainda nao implementada.\n");
}
void historicodeAtendimento(void)
{
    printf("Historico ainda nao implementado.\n");
}
