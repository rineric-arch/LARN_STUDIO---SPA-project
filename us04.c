
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "estruturas.h"
#include "pacientes.h"
#include "interface.h"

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
        if (!isspace((unsigned char)entrada[i]))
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

    if (strlen(entrada) >= capacidade)
    {
        printf("Erro: texto excede o tamanho permitido.\n");
        return 0;
    }

    strcpy(destino, entrada);
    return 1;
}

// Verifica se o nome contem o texto pesquisado
static int us04NomeContem(
    const char nome[],
    const char trecho[])
{
    for (size_t i = 0; nome[i] != '\0'; i++)
    {
        size_t j = 0;

        while (trecho[j] != '\0' &&
               nome[i + j] != '\0' &&
               tolower((unsigned char)nome[i + j]) ==
               tolower((unsigned char)trecho[j]))
        {
            j++;
        }

        if (trecho[j] == '\0')
            return 1;
    }

    return 0;
}

// Exibe os dados do paciente encontrado
static void us04MostrarPaciente(
    const struct paciente *p)
{
    printf("\n--- PACIENTE ENCONTRADO ---\n");
    printf("Nome: %s\n", p->nome);
    printf("Codigo/CPF: %s\n", p->codigo_paciente);

    printf("Idade: %d %s\n",
           p->idade,
           p->unidade_idade == MESES ? "meses" : "anos");

    printf("Sintomas: %s\n", p->sintomas);
    printf("Setor: %d\n", p->setor);
    printf("Classificacao: %d\n", p->classificacao);
    printf("Prioridade: %d\n", p->prioridade);
    printf("Ordem de chegada: %d\n", p->ordem_chegada);
    printf("Status: %d\n", p->status);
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
            "3.Buscar paciente pelo codigo (CPF)\n"
            "0.Retornar ao menu\n"
        );

        opcaobuscar = lerInteiroValido(
            "Escolha: ", 0, 3
        );

        switch (opcaobuscar)
        {
        case 1:
        case 3:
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
                "Digite o CPF: ", cpf, sizeof(cpf)))
            {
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
                us04MostrarPaciente(&pacientes[indice]);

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
                "Digite parte do nome: ",
                trecho,
                sizeof(trecho)))
            {
                pausarTela();
                break;
            }

            for (int i = 0; i < totalPacientes; i++)
            {
                if (us04NomeContem(
                    pacientes[i].nome, trecho))
                {
                    us04MostrarPaciente(&pacientes[i]);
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
