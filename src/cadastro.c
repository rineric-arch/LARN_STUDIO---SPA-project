#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "pacientes.h"
#include "interface.h"

int codigo_existente(char *codigo){
    for (int i=0;i<totalPacientes;i++){
        if(strcmp(pacientes[i].codigo_paciente,codigo)==0){
            return 1;
        }
    }
    return 0;
}
void cadastrarPaciente(void){
   char nome[200], CPF[15], resposta[400], sintomas[400];
   int idade, unidade_idade, setor;
   int classificacao = 0;
   int prioridade1 = EMERGENCIA;
   int prioridade2 = URGENTE;
   int prioridade3 = POUCO_URGENTE;


   printf("Digite o nome do paciente:\n");
   if (fgets(nome,200,stdin) == NULL) return;
   nome[strcspn(nome,"\r\n")]=0;

   do{
   printf("Digite o número do CPF do paciente cadastrado:\n");
   if (fgets(CPF,15,stdin) == NULL) return;
   CPF[strcspn(CPF,"\r\n")]=0;
   if (strchr(CPF, '\n') == NULL && strlen(CPF) == 14) limparBuffer();
   if(codigo_existente(CPF)){
        printf("Esse CPF já está cadastrado!Digite outro.\n");
   }
 }
   while(codigo_existente(CPF));

   printf("Digite a idade do paciente:\n");
   idade = lerInteiroValido("Idade: ", 0, 1500);
   if(idade<14){
    printf("Paciente irá para o setor Pediatrico\n");
   }
   if(idade>60){
    classificacao=prioridade1;
    printf("Paciente é pulseira vermelha\n");
   }
   printf("[1] Anos \n [2]Meses");
   printf("Digite a unidade com base na idade do paciente:\n");
   unidade_idade = lerInteiroValido("Unidade: ", 1, 2);
   if(unidade_idade==2){
    printf("Paciente irá para o setor Pediatrico\n");
   }
   printf("Descreva os sintomas:\n");
   if (fgets(sintomas, sizeof sintomas, stdin) == NULL) return;
   sintomas[strcspn(sintomas,"\r\n")]=0;


   printf("Digite Sim ou Não para a classificação da urgência dos sintomas do paciente");
   //bloco vermelho//
   printf("O paciente está sem respirar, com falta de oxigênio ou lábios roxos, queimaduras graves ou feridas expostas:\n");
   if (fgets(resposta,400,stdin) == NULL) return;
   if(resposta[0]=='S' || resposta[0]=='s'){
    classificacao=prioridade1;
    printf("Paciente é pulseira vermelha\n");
   }
   else{
    printf("Existe hemorragia grave não controlada, choque ou pressão arterial muito baixa(PAS<90mmHg), ou fraturas expostas no corpo:\n");
    if (fgets(resposta,400,stdin) == NULL) return;
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade1;
      printf("Paciente é pulseira vermelha\n");
    }
    else{
      printf("O paciente apresenta alteração no nível de consciência, confusão mental intensa, desmaios ou convulsões:\n");
      if (fgets(resposta,400,stdin) == NULL) return;
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade1;
        printf("Paciente é pulseira vermelha\n");
      }
    }
   }
   if(classificacao==0){
    //bloco amarelo//
    printf("O paciente relata dor aguda de forte intensidade(nota de 8 a 10 na escala de dor) que limita suas atividades diárias:\n");
    if (fgets(resposta,400,stdin) == NULL) return;
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade2;
      printf("Paciente é pulseira amarela\n");
    }
    else{
      printf("O paciente relata episódios de vômitos persistentes, enjoos e diarréias intensas, com forte desidratação:\n");
      if (fgets(resposta,400,stdin) == NULL) return;
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade2;
        printf("Paciente é pulseira amarela\n");
      }
      else{
        printf("O paciente apresenta febre alta persistente acompahada de fortes dores de cabeça ou rigidez na nuca:\n");
        if (fgets(resposta,400,stdin) == NULL) return;
        if(resposta[0]=='S' || resposta[0]=='s'){
          classificacao=prioridade2;
          printf("Paciente é pulseira amarela\n");
        }
      }
    }
   }
   if(classificacao==0){
    //bloco verde//
    printf("O paciente possui sintomas leves, como coriza, tosse leve ou dor de garganta, com duração superior a 24 horas:\n");
    if (fgets(resposta,400,stdin) == NULL) return;
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade3;
      printf("Paciente é pulseira verde\n");
    }
    else{
      printf("O paciente apresenta traumas leves no corpo ou feridas superficiais na pele, sem febre ou desmaio:\n");
      if (fgets(resposta,400,stdin) == NULL) return;
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade3;
        printf("Paciente é pulseira verde\n");
      }
      else{
        printf("O paciente busca atendimento de rotina ou renovação de receita:\n");
        if (fgets(resposta,400,stdin) == NULL) return;
        if(resposta[0]=='S' || resposta[0]=='s'){
          classificacao=prioridade3;
          printf("Paciente é pulseira verde\n");
        }
      }
    }
   }

   printf("[1]Clínica geral \n [2]Pediatria \n [3]Ortorpedia \n [4]Emergência");
   printf("Digite o setor que o paciente será encaminhado:\n");
   setor = lerInteiroValido("Setor: ", 1, 4);

   if (classificacao == 0) {
       classificacao = lerInteiroValido("Classificacao (1 a 3): ", 1, 3);
   }
   if(totalPacientes==capacidadePacientes){
    int novaCapacidade;
    if(capacidadePacientes==0)
      novaCapacidade=10;
    else
      novaCapacidade=capacidadePacientes * 2;
    struct paciente *temporario = realloc(pacientes, novaCapacidade * sizeof(struct paciente));
    if (temporario == NULL) {
        printf("Erro ao reservar memoria.\n");
        return;
    }
    pacientes=temporario;
    capacidadePacientes=novaCapacidade;
   }
   strcpy(pacientes[totalPacientes].nome, nome);
   strcpy(pacientes[totalPacientes].codigo_paciente, CPF);
   pacientes[totalPacientes].idade=idade;
   pacientes[totalPacientes].unidade_idade=unidade_idade;
   strcpy(pacientes[totalPacientes].sintomas, sintomas);
   pacientes[totalPacientes].setor=setor;
   pacientes[totalPacientes].classificacao=classificacao;
   pacientes[totalPacientes].prioridade=classificacao;
   int ordem_chegada=1;
   for (int i=0;i<totalPacientes;i++) {
       if (pacientes[i].ordem_chegada >= ordem_chegada) {
           ordem_chegada=pacientes[i].ordem_chegada+1;
       }
   }
   pacientes[totalPacientes].ordem_chegada=ordem_chegada;
   pacientes[totalPacientes].status=AGUARDANDO;
   totalPacientes++;
   printf("Paciente cadastrado com sucesso.\n");
   pausarTela();
}
