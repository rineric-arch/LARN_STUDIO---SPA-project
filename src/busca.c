
#include <stdio.h>
#include <string.h>
#include "estruturas.h"
#include "pacientes.h"
#include "interface.h"
#include "codigos.h"
#include "atendimentos.h"

// Le o texto digitado pelo usuario
static int us04LerBusca(
    const char *mensagem,
    char destino[],
    size_t capacidade)
{
    char entrada[512];
    int c;
    int temConteudo = 0;

    printf("%s", mensagem);

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        return 0;

    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        while ((c = getchar()) != '\n' && c != EOF) { }

        printf("Erro: texto muito longo.\n");
        return 0;
    }

    entrada[strcspn(entrada, "\r\n")] = '\0';

    for (size_t i = 0; entrada[i] != '\0'; i++)
    {
        if (entrada[i] != ' ' && entrada[i] != '\t' &&
            entrada[i] != '\v' && entrada[i] != '\f')
        {
            temConteudo = 1;
            break;
        }
    }

    if (!temConteudo)
    {
        printf("Erro: Este campo nao pode ficar em branco!\n");
        return 0;
    }

    int inicio = 0;
    while (entrada[inicio] == ' ' || entrada[inicio] == '\t') inicio++;
    if (inicio > 0) memmove(entrada, entrada + inicio, strlen(entrada + inicio) + 1);
    int fim = (int)strlen(entrada);
    while (fim > 0 && (entrada[fim - 1] == ' ' || entrada[fim - 1] == '\t')) entrada[--fim] = 0;
    if (strcmp(entrada, "0") == 0)
    {
        printf("Busca cancelada.\n");
        return 0;
    }

    if (strlen(entrada) >= capacidade)
    {
        printf("Erro: texto excede o tamanho permitido.\n");
        return 0;
    }

    strcpy(destino, entrada);
    return 1;
}

// Verifica se o nome contem o texto pesquisado
static int us04NomeContem(const char nome[], const char trecho[])
{
    char nomeBusca[200];
    char textoBusca[200];
    strcpy(nomeBusca, nome);
    strcpy(textoBusca, trecho);
    for (int i = 0; nomeBusca[i] != 0; i++)
    {
        if (nomeBusca[i] >= 'A' && nomeBusca[i] <= 'Z')
            nomeBusca[i] = nomeBusca[i] - 'A' + 'a';
    }
    for (int i = 0; textoBusca[i] != 0; i++)
    {
        if (textoBusca[i] >= 'A' && textoBusca[i] <= 'Z')
            textoBusca[i] = textoBusca[i] - 'A' + 'a';
    }
    for (int i = 0; nomeBusca[i] != 0; i++)
    {
        int j = 0;
        while (textoBusca[j] != 0 && nomeBusca[i + j] != 0 &&
               nomeBusca[i + j] == textoBusca[j]) j++;
        if (textoBusca[j] == 0) return 1;
    }
    return 0;
}

// Exibe os dados do paciente encontrado
static void us04MostrarPaciente(int indice)
{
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
            "Ficha: %s\n"
            "CPF: %s\n"
            "Idade: %d (%s)\n"
            "Sintomas: %s\n"
            "Setor: %s\n"
            "Classificacao: %s\n"
            "Prioridade: %s\n"
            "Ordem de chegada: %d\n"
            "Status: %s\n",
            pacientes[indice].nome,
            pacientes[indice].ficha,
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

// US004 - BUSCAR PACIENTE
void buscarPaciente(void)
{
    int opcaobuscar;

    do
    {
        limparTela();

        printf(
            "1.Buscar paciente pelo cpf\n"
            "2.Buscar paciente por parte do nome\n"
            "3.Buscar pela ficha do atendimento\n"
            "0.Retornar ao menu\n"
        );

        opcaobuscar = lerInteiroValido(
            "Escolha: ", 0, 3
        );

        switch (opcaobuscar)
        {
        case 1:
        {
            char cpf[15];
            int indice = -1;

            if (totalPacientes <= 0 || pacientes == NULL)
            {
                printf("Nenhum paciente cadastrado.\n");
                pausarTela();
                break;
            }

            if (!us04LerBusca(
                "Digite o CPF (11 numeros) ou 0 para voltar: ", cpf, sizeof(cpf)))
            {
                pausarTela();
                break;
            }

            int cpfValido = 1;
            if (strlen(cpf) != 11) cpfValido = 0;
            for (int i = 0; cpf[i] != 0; i++)
            {
                if (cpf[i] < '0' || cpf[i] > '9') cpfValido = 0;
            }
            if (!cpfValido)
            {
                printf("CPF deve possuir 11 numeros, sem pontos ou traco.\n");
                pausarTela();
                break;
            }

            for (int i = 0; i < totalPacientes; i++)
            {
                if (strcmp(
                    pacientes[i].codigo_paciente, cpf) == 0)
                {
                    indice = i;
                    break;
                }
            }

            if (indice == -1)
                printf("Paciente nao encontrado.\n");
            else
                us04MostrarPaciente(indice);

            pausarTela();
            break;
        }

        case 3:
        {
            char ficha[16];
            if (!us04LerBusca("Digite a ficha (N001, P001 ou R001) ou 0 para voltar: ", ficha, sizeof ficha))
            {
                pausarTela();
                break;
            }
            normalizarCodigoFicha(ficha);
            if (!numeroCodigoFicha(ficha))
            {
                printf("Ficha invalida. Use N, P ou R seguido da numeracao.\n");
                pausarTela();
                break;
            }
            int encontrado = 0;
            for (int i = 0; i < totalPacientes; i++)
            {
                if (strcmp(pacientes[i].ficha, ficha) == 0)
                {
                    us04MostrarPaciente(i);
                    encontrado = 1;
                    break;
                }
            }
            if (!encontrado)
            {
                for (int i = 0; i < totalAtendimentos; i++)
                {
                    if (strcmp(atendimentos[i].ficha, ficha) == 0)
                    {
                        mostrarAtendimento(i);
                        encontrado = 1;
                        break;
                    }
                }
            }
            if (!encontrado) printf("Ficha nao encontrada.\n");
            pausarTela();
            break;
        }

        case 2:
        {
            char trecho[200];
            int encontrados = 0;

            if (totalPacientes <= 0 || pacientes == NULL)
            {
                printf("Nenhum paciente cadastrado.\n");
                pausarTela();
                break;
            }

            if (!us04LerBusca(
                "Digite parte do nome ou 0 para voltar: ",
                trecho,
                sizeof(trecho)))
            {
                pausarTela();
                break;
            }

            int textoValido = 1, temLetra = 0;
            for (int i = 0; trecho[i] != 0; i++)
            {
                unsigned char letra = (unsigned char)trecho[i];
                if ((letra >= 'A' && letra <= 'Z') ||
                    (letra >= 'a' && letra <= 'z') || letra >= 128) temLetra = 1;
                else if (letra != ' ' && letra != '-' && letra != '\'') textoValido = 0;
            }
            if (!textoValido || !temLetra)
            {
                printf("Busca por nome deve conter letras, espacos, hifen ou apostrofo.\n");
                pausarTela();
                break;
            }

            for (int i = 0; i < totalPacientes; i++)
            {
                if (us04NomeContem(
                    pacientes[i].nome, trecho))
                {
                    us04MostrarPaciente(i);
                    encontrados++;
                }
            }

            if (encontrados == 0)
                printf("Nenhum paciente encontrado.\n");
            else
                printf("\nTotal encontrado: %d\n", encontrados);

            pausarTela();
            break;
        }

        case 0:
            break;
        }

    } while (opcaobuscar != 0);
}
