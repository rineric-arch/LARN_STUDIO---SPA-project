#ifndef SPA_ATENDIMENTOS
#define SPA_ATENDIMENTOS
#include <estruturas.h>
#include <time.h>

void filadeEspera();
void gerenciarAtendimento();

void iniciarAtendimento(){
  int setor;
  int i;
  int indice_primeiro=-1;
  int menor_ordem=99999;

  printf("INICIANDO ATENDIMENTO\n");
  
  printf("[1]Clínica Geral \n [2]Pediatria \n [3]Ortorpedia \n [4]Emergência");
  printf("Digite o setor do paciente:\n");
  scanf("%d", &setor);
  getchar();
  
  
  for(i=0;i<totalPacientes;i++){
    if(pacientes[i].setor==setor && pacientes[i].status==1){
        printf("Existe um paciente sendo atendido nesse setor, aguarde a finalização do atendimento.\n");
        printf("Paciente %s\n", pacientes[i].nome);
        return 0;
    }
  }
  for(i=0;i<totalPacientes;i++){
    if(pacientes[i].setor==setor && pacientes[i].status ==0){
        if(pacientes[i].ordem_chegada<menor_ordem){
            menor_ordem=pacientes[i].ordem_chegada;
            indice_primeiro=i;
        }
    }
  }
  if(indice_primeiro==-1){
    printf("Não existem pacientes aguardando na fila de espera desse setor\n");
    return;
  }
  pacientes[indice_primeiro].status=1;
  printf("Chamando paciente %s para atendimento no setor %d\n", pacientes[indice_primeiro].nome,setor);

  if(totalAtendimentos==capacidadeAtendimentos){
    if(capacidadeAtendimentos==0)
    capacidadeAtendimentos=10;
    else 
    capacidadeAtendimentos=capacidadeAtendimentos *2;

    atendimentos=realloc(atendimentos,capacidadeAtendimentos*sizeof(struct atendimento));
  }
    struct atendimento *novo=&atendimentos[totalAtendimentos];

    novo->codigo=totalAtendimentos+1;
    strcpy(novo->codigo_paciente,pacientes[indice_primeiro].codigo_paciente);
    novo->idade=pacientes[indice_primeiro].idade;
    novo->unidade_idade=pacientes[indice_primeiro].unidade_idade;
    strcpy(novo->sintomas,pacientes[indice_primeiro].resposta);
    novo->setor=setor;
    novo->classificacao=pacientes[indice_primeiro].classificacao;
    
    time_t agora=time(NULL);
    struct tm *d=localtime(&agora);
    sprintf(novo->data, "%02d/%02d/%04d", d->tm_mday, d->tm_mon+1, d->tm_year+1900);

    novo->turno=0;
    novo->duracao=0;
    novo->status=1;//1=em atendimento

    printf("Ficha criada! codigo do atendimento: %d\n", novo->codigo);
    printf("Data: %s\n", novo->data);

    totalAtendimentos++;
}



void finalizarAtendimento();
void historicodeAtendimento();
#endif