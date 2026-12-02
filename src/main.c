#include <stdio.h>
#include <stdlib.h>
#include "interface.h"
#include "pacientes.h"
#include "atendimentos.h"
#include "estruturas.h"
#include "relatorio.h"
#include "arquivos.h"
struct paciente *pacientes = NULL;
int totalPacientes = 0;
int capacidadePacientes = 0;
struct atendimento *atendimentos = NULL;
int totalAtendimentos = 0;
int capacidadeAtendimentos = 0;

int main(void)
{

    int opcaomenu;
    carregarDados();
        do
        {
            limparTela();

        printf("\n   ===MENU SPA===   \n"
        "1.Cadastro de paciente\n"
        "2.lista de pacientes\n"
        "3.Buscar paciente\n"
        "4.Gerenciar cadastro de paciente\n"
        "5.Fila de espera\n"
        "6.Gerenciar atendimento\n"
        "7.Gerar relatorio\n"
        "0.sair \n"
                 );
    opcaomenu = lerInteiroValido("Escolha uma opcao: ", 0, 7);

            switch (opcaomenu)
            {
            case 1:
                    cadastrarPaciente();
                break;

            case 2:
                    listarPaciente(pacientes, totalPacientes);
                break;

            case 3:
                    buscarPaciente();
                break;

            case 4:
                    gerenciarCadastro();
                break;

            case 5:
                    filadeEspera();
                    pausarTela();
                break;

            case 6:
                    gerenciarAtendimento();
                break;

            case 7:
                    gerarRelatorio(pacientes, totalPacientes, atendimentos, totalAtendimentos);
                    pausarTela();
                break;
            case 0:
                    printf("encerrando o programa\n");
                break;

            default:
                    printf("opcao invalida\n");
                    pausarTela();
                break;
            }
        }
        while (opcaomenu != 0);
        
        salvarDados();


        free(pacientes);
        free(atendimentos);
        return 0;

}
