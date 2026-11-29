#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pacientes.h"
#include "atendimentos.h"
#include "interface.h"
void listarPaciente(const struct paciente pacientes[], int quantidade)
{
    int opcaolistar;
    int statusSelecionado = 0;
    int filtroSelecionado = 0;
    int valorFiltroselecionado = 0;
    int ordenacaoSelecionada = 0;
    const char *nomesStatus[] = {
        "Todos",
        "Aguardando",
        "Em atendimento",
        "Atendidos"
    };
    const char *nomesFiltro[] = {
        "Sem filtro",
        "Classificacao",
        "Setor"

    };
    const char *nomesValorfiltro[] = {
        "",
        "clinica",
        "pediatria",
        "ortopedia",
        "emergencia"
    };

    const char *nomesClassificacao[] = {
        "", "Emergencia", "Urgente", "Pouco urgente"
    };
    const char *nomesOrdenacao[] = {
        "Ordenacao atual",
        "Por nome",
        "Por codigo",
        "Por Prioridade"
    };

do
{
   limparTela();
   const char *textoValorFiltro = "";

if (filtroSelecionado == 1)
{
    textoValorFiltro = nomesClassificacao[valorFiltroselecionado];
}
else if (filtroSelecionado == 2)
{
    textoValorFiltro = nomesValorfiltro[valorFiltroselecionado];
}
   printf(
    "\n ===LISTAR PACIENTES=== \n"
    "Status: %s\n"
    "Filtro adicional: %s %s\n"
    "Ordenacao: %s\n"
    "1.Selecionar status\n"
    "2.Selecionar filtro adicional\n"
    "3.Selecionar ordenacao\n"
    "4.Mostrar Resultado\n"
    "0.Retornar ao menu\n",
    nomesStatus[statusSelecionado], nomesFiltro[filtroSelecionado], textoValorFiltro, nomesOrdenacao[ordenacaoSelecionada]
         );
         opcaolistar = lerInteiroValido("Escolha: ", 0, 4);
    switch (opcaolistar)
    {
    case 1:
        {
    int novoStatus;

    printf(
        "\n0. Todos\n"
        "1. Aguardando\n"
        "2. Em atendimento\n"
        "3. Atendidos\n"
    );

    if ((novoStatus = lerInteiroValido("Escolha: ", 0, 3)) >= 0)
    {
        if (novoStatus >= 0 && novoStatus <= 3)
        {
            statusSelecionado = novoStatus;
        }
        else
        {
            printf("Status invalido.\n");
            pausarTela();
        }
    }

}
        break;
    case 2:
        {
            int novoFiltro;
        printf(
        "\n0.Sem filtro\n"
        "1. Classificacao\n"
        "2.Setor\n"
         );
    if ((novoFiltro = lerInteiroValido("Escolha: ", 0, 2)) >= 0)
    {
        if(novoFiltro >= 0 && novoFiltro <= 2)
        {
           if (novoFiltro == 0)
{
    filtroSelecionado = 0;
    valorFiltroselecionado = 0;
}
            else if (novoFiltro == 1)
            {
                int classificacao;
                printf("\n1.Emergencia\n2.Urgente\n3.Pouco urgente\n0.Voltar\n");
                classificacao = lerInteiroValido("Escolha: ", 0, 3);
                if (classificacao == 0) break;
                filtroSelecionado = novoFiltro;
                valorFiltroselecionado = classificacao;
            }
            else if (novoFiltro == 2)
            {

                int setor;
                printf(
                "\nSelecione o setor:\n"
                "1.clinica\n"
                "2.pediatria\n"
                "3.ortepedia\n"
                "4.emergencia\n"
                "0.Voltar\n"
                );
                    if ((setor = lerInteiroValido("Escolha: ", 0, 4)) >= 1)
                    {
                        if (setor < 1 || setor > 4)
                        {
                             printf("Nao e uma opcao valida.\n");
                                 pausarTela();
                        }
                        else
                        {
                            filtroSelecionado = novoFiltro;
                            valorFiltroselecionado = setor;
                        }
}

            }


        }
        else
        {
             printf("Filtro invalido.\n");
            pausarTela();
        }

    }
        }
        break;
    case 3:
       {
        int novaOrdenacao;
        printf(
            "\n0.Ordenacao atual\n"
            "1.Por nome\n"
            "2.Por codigo\n"
            "3.Por prioridade\n"
        );
        if ((novaOrdenacao = lerInteiroValido("Escolha: ", 0, 3)) >= 0)
        {
            if (novaOrdenacao >= 0 && novaOrdenacao <= 3)
            {
                ordenacaoSelecionada = novaOrdenacao;
            }
            else
            {
                printf("ordenacao invalida.\n");
                pausarTela();
            }

        }
       }
        break;
    case 4:
    {

     if (quantidade == 0)
       {
        printf("nenhum paciente cadastrado.\n");
        pausarTela();
        break;
       }

 int indiceSelecionados[quantidade];
int j = 0;
printf("Pacientes cadastrados: %d\n", quantidade);
    for (int i = 0; i < quantidade; i++)
    {


            if (statusSelecionado == 0 || pacientes[i].status == statusSelecionado)
        {
            if (filtroSelecionado == 0 ||(filtroSelecionado == 1 && pacientes[i].classificacao == valorFiltroselecionado) || (filtroSelecionado == 2 && pacientes[i].setor == valorFiltroselecionado))
            {
                indiceSelecionados[j] = i;
                j++;
            }

        }
}
        if (ordenacaoSelecionada == 1)
        {
            for (int passagem = 0; passagem < j - 1; passagem++)
            {
                for (int k = 0; k < j - 1 - passagem; k++)
                {
                    if (strcmp(pacientes[indiceSelecionados[k]].nome, pacientes[indiceSelecionados[k + 1]].nome) > 0)
                    {
                        int auxiliar = indiceSelecionados[k];
                        indiceSelecionados[k] = indiceSelecionados[k + 1];
                        indiceSelecionados[k + 1] = auxiliar;
                    }
                }
            }
        }
        else if (ordenacaoSelecionada == 2)
        {
            for (int passagem = 0; passagem < j - 1; passagem++)
            {
                for (int k = 0; k < j - 1 - passagem; k++)
                {
                    if (strcmp(pacientes[indiceSelecionados[k]].codigo_paciente, pacientes[indiceSelecionados[k + 1]].codigo_paciente) > 0)
                    {
                        int auxiliar = indiceSelecionados[k];
                        indiceSelecionados[k] = indiceSelecionados[k + 1];
                        indiceSelecionados[k + 1] = auxiliar;
                    }
                }
            }
        }
        else if (ordenacaoSelecionada == 3)
        {
            for (int passagem = 0; passagem < j - 1; passagem++)
            {
                for (int k = 0; k < j - 1 - passagem; k++)
                {
                    if (pacientes[indiceSelecionados[k]].prioridade > pacientes[indiceSelecionados[k + 1]].prioridade)
                    {
                        int auxiliar = indiceSelecionados[k];
                        indiceSelecionados[k] = indiceSelecionados[k + 1];
                        indiceSelecionados[k + 1] = auxiliar;
                    }
                }
            }
        }

        if (j == 0)
{
    printf("Nenhum paciente corresponde aos filtros.\n");
    pausarTela();
    break;
}
else
{
    for (int k = 0; k < j; k++)
    {
        int indice = indiceSelecionados[k];

        const char *nomeSetor = "Nao informado";
        if (pacientes[indice].setor == CLINICA_GERAL)
        {
            nomeSetor = "Clinica geral";
        }
        else if (pacientes[indice].setor == PEDIATRIA)
        {
            nomeSetor = "Pediatria";
        }
        else if (pacientes[indice].setor == ORTOPEDIA)
        {
            nomeSetor = "Ortopedia";
        }
        else if (pacientes[indice].setor == SETOR_EMERGENCIA)
        {
            nomeSetor = "Emergencia";
        }

        const char *nomeStatus = "Nao informado";
        if (pacientes[indice].status == AGUARDANDO)
        {
            nomeStatus = "Aguardando atendimento";
        }
        else if (pacientes[indice].status == EM_ATENDIMENTO)
        {
            nomeStatus = "Em atendimento";
        }
        else if (pacientes[indice].status == ATENDIDO)
        {
            nomeStatus = "Atendido";
        }

        const char *nomeClassificacao = "Nao informada";
        if (pacientes[indice].classificacao == EMERGENCIA)
        {
            nomeClassificacao = "Vermelha (Emergencia)";
        }
        else if (pacientes[indice].classificacao == URGENTE)
        {
            nomeClassificacao = "Amarela (Urgente)";
        }
        else if (pacientes[indice].classificacao == POUCO_URGENTE)
        {
            nomeClassificacao = "Verde (Pouco urgente)";
        }

        const char *nomePrioridade = "Nao informada";
        if (pacientes[indice].prioridade == EMERGENCIA)
        {
            nomePrioridade = "Emergencia";
        }
        else if (pacientes[indice].prioridade == URGENTE)
        {
            nomePrioridade = "Urgente";
        }
        else if (pacientes[indice].prioridade == POUCO_URGENTE)
        {
            nomePrioridade = "Pouco urgente";
        }
        const char *unidade = "anos";
        if (pacientes[indice].unidade_idade == MESES)
        {
            unidade = "meses";
        }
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
            pacientes[indice].nome,
            pacientes[indice].codigo_paciente,
            pacientes[indice].idade,
            unidade,
            pacientes[indice].sintomas,
            nomeSetor,
            nomeClassificacao,
            nomePrioridade,
            pacientes[indice].ordem_chegada,
            nomeStatus
        );
    }
}
printf("Pacientes selecionados: %d\n", j);
pausarTela();
}

        break;
    case 0:
        break;
    default:
        printf("opcao invalida\n");
        pausarTela();
        break;
    }

} while (opcaolistar !=0);

}

void buscarPaciente(void)
{
    int opcaobuscar;
    do
    {
        limparTela();
        printf(
        "1.Buscar paciente pelo cpf\n"
        "2.Buscar paciente pelo nome\n"
        "3.Buscar paciente pelo codigo\n"
        "0.Retornar ao menu\n"
              );
        opcaobuscar = lerInteiroValido("Escolha: ", 0, 3);
        switch (opcaobuscar)
        {
        case 1:
            //adicionar funçao relacionada ao filtro de busca
            break;
        case 2:
            //adicionar funçao relacionada ao filtro de busca
            break;
        case 3:
            //adicionar funçao relacionada ao filtro de busca
            break;
        case 0:
            break;
        default:
            printf("opcao invalida\n");
            pausarTela();
            break;
        }

    } while (opcaobuscar !=0);

}

void gerenciarCadastro(void)
{
    int opcaogerenciar;
    do
    {
        limparTela();
        printf(
        "1.Editar cadastro\n"
        "2.Excluir cadastro\n"
        "0.Retornar ao menu\n"
              );
        opcaogerenciar = lerInteiroValido("Escolha: ", 0, 2);
        switch (opcaogerenciar)
        {
        case 1:
            alterarCadastro(pacientes, totalPacientes);
            pausarTela();
            break;
        case 2:
            excluirCadastro(&pacientes, &totalPacientes, &capacidadePacientes);
            pausarTela();
            break;
        case 0:
            break;
        default:
            printf("opcao invalida\n");
            pausarTela();
            break;
        }

    } while (opcaogerenciar !=0);
}
