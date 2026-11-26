
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"

// Funcao numerica feita pela equipe
int lerInteiroValido(const char *mensagem, int min, int max);

// Localiza um paciente pelo CPF
static int localizarPacienteCPF(
    const Paciente pacientes[],
    int totalPacientes,
    const char cpf[])
{
    for (int i = 0; i < totalPacientes; i++)
    {
        if (strcmp(pacientes[i].codigo_paciente, cpf) == 0)
        {
            return i;
        }
    }

    return -1;
}

// Le o CPF sem ultrapassar o tamanho permitido
static int lerCPFBusca(char cpf[15])
{
    char entrada[64];

    printf("Digite o CPF do paciente: ");

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        return 0;

    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        int c;

        while ((c = getchar()) != '\n' && c != EOF)
        {
        }

        printf("Erro: CPF muito longo.\n");
        return 0;
    }

    entrada[strcspn(entrada, "\n")] = '\0';

    if (entrada[0] == '\0')
    {
        printf("Erro: Este campo nao pode ficar em branco!\n");
        return 0;
    }

    if (strlen(entrada) >= 15)
    {
        printf("CPF maior que o permitido.\n");
        return 0;
    }

    strcpy(cpf, entrada);
    return 1;
}

// ALTERAR CADASTRO
int alterarCadastro(Paciente pacientes[], int totalPacientes)
{
    char cpf[15];

    if (pacientes == NULL || totalPacientes <= 0)
    {
        printf("Nenhum paciente cadastrado.\n");
        return 0;
    }

    if (!lerCPFBusca(cpf))
        return 0;

    int indice = localizarPacienteCPF(
        pacientes, totalPacientes, cpf
    );

    if (indice == -1)
    {
        printf("Paciente nao encontrado.\n");
        return 0;
    }

    Paciente *p = &pacientes[indice];

    if (p->status != AGUARDANDO)
    {
        printf("Paciente nao esta aguardando.\n");
        printf("Nao e permitido alterar setor ou triagem.\n");
        return 0;
    }

    printf("\nPaciente: %s\n", p->nome);

    int opcao = lerInteiroValido(
        "\n1. Alterar setor"
        "\n2. Atualizar classificacao e prioridade"
        "\n0. Cancelar"
        "\nEscolha: ",
        0, 2
    );

    switch (opcao)
    {
    case 1:
    {
        int novoSetor = lerInteiroValido(
            "Novo setor (1 a 4): ", 1, 4
        );

        if (novoSetor == p->setor)
        {
            printf("O setor ja possui esse valor.\n");
            return 0;
        }

        p->setor = novoSetor;

        printf("Setor atualizado com sucesso!\n");
        return 1;
    }

    case 2:
    {
        int novaClassificacao = lerInteiroValido(
            "Nova classificacao (1 a 3): ", 1, 3
        );

        if (p->classificacao == novaClassificacao &&
            p->prioridade == novaClassificacao)
        {
            printf("A triagem ja possui esse valor.\n");
            return 0;
        }

        p->classificacao = novaClassificacao;
        p->prioridade = novaClassificacao;

        printf("Triagem atualizada com sucesso!\n");
        return 1;
    }

    case 0:
        printf("Alteracao cancelada.\n");
        return 0;
    }

    return 0;
}

// EXCLUIR CADASTRO
int excluirCadastro(
    Paciente **pacientes,
    int *totalPacientes,
    int *capacidadePacientes)
{
    char cpf[15];

    if (pacientes == NULL || totalPacientes == NULL ||
        capacidadePacientes == NULL ||
        *pacientes == NULL || *totalPacientes <= 0)
    {
        printf("Nenhum paciente cadastrado.\n");
        return 0;
    }

    if (!lerCPFBusca(cpf))
        return 0;

    int indice = localizarPacienteCPF(
        *pacientes, *totalPacientes, cpf
    );

    if (indice == -1)
    {
        printf("Paciente nao encontrado.\n");
        return 0;
    }

    if ((*pacientes)[indice].status == EM_ATENDIMENTO)
    {
        printf("Nao e permitido excluir paciente em atendimento.\n");
        return 0;
    }

    printf("\nPaciente: %s\n", (*pacientes)[indice].nome);

    int confirmar = lerInteiroValido(
        "Confirmar exclusao? 1-Sim 0-Nao: ", 0, 1
    );

    if (confirmar == 0)
    {
        printf("Exclusao cancelada.\n");
        return 0;
    }

    // Desloca os pacientes posteriores
    for (int i = indice; i < *totalPacientes - 1; i++)
    {
        (*pacientes)[i] = (*pacientes)[i + 1];
    }

    (*totalPacientes)--;

    // Ajusta a memoria apos a exclusao
    if (*totalPacientes == 0)
    {
        free(*pacientes);
        *pacientes = NULL;
        *capacidadePacientes = 0;
    }
    else if (*capacidadePacientes > *totalPacientes)
    {
        Paciente *temp = realloc(
            *pacientes,
            (*totalPacientes) * sizeof(Paciente)
        );

        if (temp != NULL)
        {
            *pacientes = temp;
            *capacidadePacientes = *totalPacientes;
        }
    }

    printf("Cadastro excluido com sucesso!\n");

    return 1;
}
