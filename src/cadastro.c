#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "pacientes.h"
#include "interface.h"
#include "codigos.h"

int codigo_existente(char *codigo){
    for (int i=0;i<totalPacientes;i++){
        if(strcmp(pacientes[i].codigo_paciente,codigo)==0){
            return 1;
        }
    }
    return 0;
}

static int lerTextoCadastro(const char *mensagem, char texto[], int tamanho)
{
    while (1) {
        printf("%s", mensagem);

        if (fgets(texto, tamanho, stdin) == NULL) return 0;
        if (strchr(texto, '\n') == NULL && !feof(stdin)) {
            limparBuffer();
            printf("Texto muito longo. Digite novamente.\n");
            continue;
        }
        texto[strcspn(texto, "\r\n")] = 0;
        if (strcmp(texto, "0") == 0) {
            printf("Cadastro cancelado.\n");
            return 0;
        }
        int inicio = 0;
        while (texto[inicio] == ' ' || texto[inicio] == '\t') inicio++;
        if (inicio > 0) memmove(texto, texto + inicio, strlen(texto + inicio) + 1);
        int fim = (int)strlen(texto);
        while (fim > 0 && (texto[fim - 1] == ' ' || texto[fim - 1] == '\t')) {
            texto[--fim] = 0;
        }
        if (texto[0] != 0) return 1;
        printf("O campo nao pode ficar vazio.\n");
    }
}

static int cpfValido(const char cpf[])
{
    if (strlen(cpf) != 11) return 0;
    for (int i = 0; i < 11; i++) {
        if (cpf[i] < '0' || cpf[i] > '9') return 0;
    }
    return 1;
}
static int lerRespostaCadastro(char resposta[], int tamanho)
{
    while (1) {
        if (!lerTextoCadastro("Resposta (S/N): ", resposta, tamanho)) return 0;
        if (strcmp(resposta, "s") == 0 || strcmp(resposta, "S") == 0 ||
            strcmp(resposta, "sim") == 0 || strcmp(resposta, "Sim") == 0 ||
            strcmp(resposta, "SIM") == 0 || strcmp(resposta, "n") == 0 ||
            strcmp(resposta, "N") == 0 || strcmp(resposta, "nao") == 0 ||
            strcmp(resposta, "Nao") == 0 || strcmp(resposta, "NAO") == 0 ||
            strcmp(resposta, "não") == 0 || strcmp(resposta, "Não") == 0 ||
            strcmp(resposta, "NÃO") == 0) return 1;
        printf("Resposta invalida. Digite S ou N.\n");
    }
}

void cadastrarPaciente(void){
   printf("\n=== CADASTRO DE PACIENTE ===\n");
   printf("Digite 0 para cancelar nos campos de texto ou nas escolhas do menu.\n");
   printf("No campo idade, 0 e uma idade valida.\n\n");
   char nome[200], CPF[15], resposta[400], sintomas[400];
   int idade, unidade_idade, setor;
   int classificacao = 0;
   int prioridade1 = EMERGENCIA;
   int prioridade2 = URGENTE;
   int prioridade3 = POUCO_URGENTE;


   int nomeValido;
   do {
       if (!lerTextoCadastro("Digite o nome do paciente: ", nome, sizeof nome)) return;
       nomeValido = 1;
       int temLetra = 0;
       for (int i = 0; nome[i] != 0; i++) {
           unsigned char letra = (unsigned char)nome[i];
           if ((letra >= 'A' && letra <= 'Z') ||
               (letra >= 'a' && letra <= 'z') || letra >= 128) {
               temLetra = 1;
           }
           else if (letra != ' ' && letra != '-' && letra != '\'') {
               nomeValido = 0;
           }
       }
       if (!temLetra) nomeValido = 0;
       if (!nomeValido) printf("Nome invalido. Use letras, espacos, hifen ou apostrofo.\n");
   } while (!nomeValido);

   while (1) {
       if (!lerTextoCadastro("Digite o CPF (11 digitos, sem pontos ou traco): ", CPF, sizeof CPF)) return;
       if (!cpfValido(CPF)) {
           printf("CPF invalido. Confira os 11 digitos e tente novamente.\n");
       }
       else if (codigo_existente(CPF)) {
           printf("Esse CPF ja esta cadastrado! Digite outro.\n");
       }
       else break;
   }

   printf("[1] Anos\n[2] Meses\n");
   unidade_idade = lerInteiroValido("Unidade da idade: ", 0, 2);
   if (unidade_idade == 0) return;
   if (unidade_idade == ANOS) {
       idade = lerInteiroValido("Idade em anos (0 a 150): ", 0, 150);
   }
   else {
       idade = lerInteiroValido("Idade em meses (0 a 215): ", 0, 215);
   }
   if (unidade_idade == ANOS && idade > 60) {
       classificacao = prioridade1;
       printf("Paciente é pulseira vermelha\n");
   }
   if (!lerTextoCadastro("Descreva os sintomas: ", sintomas, sizeof sintomas)) return;

   printf("Digite Sim ou Não para a classificação da urgência dos sintomas do paciente");
   //bloco vermelho//
   printf("O paciente está sem respirar, com falta de oxigênio ou lábios roxos, queimaduras graves ou feridas expostas:\n");
   if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
   if(resposta[0]=='S' || resposta[0]=='s'){
    classificacao=prioridade1;
    printf("Paciente é pulseira vermelha\n");
   }
   else{
    printf("Existe hemorragia grave não controlada, choque ou pressão arterial muito baixa(PAS<90mmHg), ou fraturas expostas no corpo:\n");
    if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade1;
      printf("Paciente é pulseira vermelha\n");
    }
    else{
      printf("O paciente apresenta alteração no nível de consciência, confusão mental intensa, desmaios ou convulsões:\n");
      if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade1;
        printf("Paciente é pulseira vermelha\n");
      }
    }
   }
   if(classificacao==0){
    //bloco amarelo//
    printf("O paciente relata dor aguda de forte intensidade(nota de 8 a 10 na escala de dor) que limita suas atividades diárias:\n");
    if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade2;
      printf("Paciente é pulseira amarela\n");
    }
    else{
      printf("O paciente relata episódios de vômitos persistentes, enjoos e diarréias intensas, com forte desidratação:\n");
      if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade2;
        printf("Paciente é pulseira amarela\n");
      }
      else{
        printf("O paciente apresenta febre alta persistente acompahada de fortes dores de cabeça ou rigidez na nuca:\n");
        if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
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
    if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
    if(resposta[0]=='S' || resposta[0]=='s'){
      classificacao=prioridade3;
      printf("Paciente é pulseira verde\n");
    }
    else{
      printf("O paciente apresenta traumas leves no corpo ou feridas superficiais na pele, sem febre ou desmaio:\n");
      if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
      if(resposta[0]=='S' || resposta[0]=='s'){
        classificacao=prioridade3;
        printf("Paciente é pulseira verde\n");
      }
      else{
        printf("O paciente busca atendimento de rotina ou renovação de receita:\n");
        if (!lerRespostaCadastro(resposta, sizeof resposta)) return;
        if(resposta[0]=='S' || resposta[0]=='s'){
          classificacao=prioridade3;
          printf("Paciente é pulseira verde\n");
        }
      }
    }
   }

   if (unidade_idade == MESES || idade < 18) {
       setor = PEDIATRIA;
       printf("Paciente encaminhado para o setor Pediatrico.\n");
   }
   else {
       printf("[1]Clinica geral\n[2]Ortopedia\n[3]Emergencia\n");
       int opcaoSetor = lerInteiroValido("Setor: ", 0, 3);
       if (opcaoSetor == 0) return;

    if (opcaoSetor == 1) {
        setor = CLINICA_GERAL;
    }
    else if (opcaoSetor == 2) {
        setor = ORTOPEDIA;
    }
    else {
        setor = SETOR_EMERGENCIA;
    }

   }

   if (classificacao == 0) {
       classificacao = lerInteiroValido("Classificacao (1-Vermelha/Emergencia; 2-Amarela/Urgente; 3-Verde/Pouco urgente): ", 0, 3);
       if (classificacao == 0) return;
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
   if (!gerarCodigoFicha(pacientes[totalPacientes].ficha, classificacao, 0)) return;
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
   printf("Paciente cadastrado com sucesso. Ficha: %s\n", pacientes[totalPacientes - 1].ficha);
   pausarTela();
}
