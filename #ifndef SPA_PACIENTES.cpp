#ifndef SPA_PACIENTES
#define SPA_PACIENTES
#include <estruras.h>
#include <time.h>

int codigo_existente(char *codigo){
    for (int i=0;i<totalPacientes;i++){
        if(strcmp(pacientes[i].codigo_paciente,codigo)==0){
            return 1;
        }
    }
    return 0;
}
void cadastrarPaciente(){
   
   printf("Digite o nome do paciente:\n")
   fgets(nome,200,stdin);
   
   do{
   printf("Digite o número do CPF do paciente cadastrado:\n");
   fgets(CPF,15,stdin);
   CPF[strcmp(CPF,"\n")]=0;
   if(CPF(CPF)){
        printf("Esse CPF já está cadastrado!Digite outro.\n");
   }
 }
   while(CPF(CPF));

   printf("Digite a idade do paciente:\n");
   scanf("%d", &idade);
   if(idade<14){
    printf("Paciente irá para o setor Pediatrico\n");
   }
   if(idade>60){
    classificacao=prioridade1;
    printf("Paciente é pulseira vermelha\n");
   }
   printf("[1] Anos \n [2]Meses");
   printf("Digite a unidade com base na idade do paciente:\n");
   scanf("%d", &unidade_idade);
   if(unidade_idade==2){
    printf("Paciente irá para o setor Pediatrico\n");
   }
   getchar(); //limpa
   



   printf("Digite Sim ou Não para a classificação da urgência dos sintomas do paciente");
   //bloco vermelho//
   printf("O paciente está sem respirar, com falta de oxigênio ou lábios roxos, queimaduras graves ou feridas expostas:\n");
   fgets(resposta, 400, stdin);
   if(resposta[0]=='S' || resposta[0]=='s'){
    classificacao=prioridade1;
    printf("Paciente é pulseira vermelha\n");
   }
   else{
    printf("Existe hemorragia grave não controlada, choque ou pressão arterial muito baixa(PAS<90mmHg), ou fraturas expostas no corpo:\n");
    fgets(resposta,400,stdin);
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade1;
      printf("Paciente é pulseira vermelha\n");
    }
    else{
      printf("O paciente apresenta alteração no nível de consciência, confusão mental intensa, desmaios ou convulsões:\n");
      fgets(resposta,400,stdin);
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade1;
        printf("Paciente é pulseira vermelha\n");
      }
    }
   }
   if(classificacao==0){
    //bloco amarelo//
    printf("O paciente relata dor aguda de forte intensidade(nota de 8 a 10 na escala de dor) que limita suas atividades diárias:\n");
    fgets(resposta,400,stdin);
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade2;
      printf("Paciente é pulseira amarela\n");
    }
    else{
      printf("O paciente relata episódios de vômitos persistentes, enjoos e diarréias intensas, com forte desidratação:\n");
      fgets(resposta,400,stdin);
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade2;
        printf("Paciente é pulseira amarela\n");
      }
      else{
        printf("O paciente apresenta febre alta persistente acompahada de fortes dores de cabeça ou rigidez na nuca:\n");
        fgets(resposta,400,stdin);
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
    fgets(resposta,400,stdin);
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade3;
      printf("Paciente é pulseira verde\n");
    }
    else{
      printf("O paciente apresenta traumas leves no corpo ou feridas superficiais na pele, sem febre ou desmaio:\n");
      fgets(resposta,400,stdin);
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade3;
        printf("Paciente é pulseira verde\n");
      }
      else{
        printf("O paciente busca atendimento de rotina ou renovação de receita:\n");
        if(resposta[0]=='S' || resposta[0]=='s'){
          classificacao=prioridade3;
          printf("Paciente é pulseira verde\n");
        }
      }
    }
   }



   printf("[1]Clínica geral \n [2]Pediatria \n [3]Ortorpedia \n [4]Emergência");
   printf("Digite o setor que o paciente será encaminhado:\n");
   scanf("%d", &setor);
   getchar();




  int usados[600]={0};
  int gerarcodigo(){
  do{
    codigo_paciente=rand()%600;}
    while(usados[codigo_paciente]==1);
    usados[codigo_paciente]=1;
    return codigo_paciente;
  }
  int main(){
    srand(time(NULL));
    for(int j=0;j<10;j++){
      int codigo=gerarcodigo();
      printf("Código do paciente é 0%3d\n",codigo);
    }
  }
  



   if(totalPacientes==capacidadedePacientes){
    if(capacidadePacientes==0)
      capacidadePacientes=10;
    else
    capacidadePacientes=capacidadePacientes * 2;

    pacientes= realloc(pacientes,capacidadePacientes*sizeof(struct paciente));
   }
   //salva o paciente novo
   strcpy(pacientes[totalPacientes].codigo_paciente, codigo_paciente);
   //salvamento dos dados do paciente
   totalPacientes++;
}



void listarPaciente();
void buscarPaciente();
void gerenciarCadastro();
#endif