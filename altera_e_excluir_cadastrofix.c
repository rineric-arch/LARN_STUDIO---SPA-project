#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "estruturas.h"
#include "pacientes.h"
#include "interface.h"

// Funcao numerica feita pela equipe (deve consumir a linha de entrada).
int lerInteiroValido(const char *mensagem, int min, int max);

// Localiza o paciente pelo CPF; devolve -1 se nao encontrar.
static int localizarPacienteCPF(
    const struct paciente pacientes[],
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

// Le o CPF sem ultrapassar os 15 bytes do campo.
static int lerCPFBusca(char cpf[15])
{
    char entrada[64];
    printf("Digite o CPF do paciente: ");

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        return 0;

    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        printf("Erro: CPF muito longo.\n");
        return 0;
    }

    entrada[strcspn(entrada, "\r\n")] = '\0';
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

// Le nome e sintomas: rejeita texto vazio e evita exceder o vetor.
static int lerTextoObrigatorio(
    const char *mensagem, char destino[], size_t capacidade)
{
    char entrada[512];
    int temConteudo = 0;

    printf("%s", mensagem);
    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        return 0;

    if (strchr(entrada, '\n') == NULL && !feof(stdin))
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        printf("Erro: Texto muito longo.\n");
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
        printf("Erro: Texto excede o tamanho permitido.\n");
        return 0;
    }

    strcpy(destino, entrada);
    return 1;
}

// US005: ALTERAR CADASTRO
// Retorna 1 somente quando um dado foi efetivamente modificado.
int alterarCadastro(struct paciente pacientes[], int totalPacientes)
{
    char cpf[15];

    if (pacientes == NULL || totalPacientes <= 0)
    {
        printf("Nenhum paciente cadastrado.\n");
        return 0;
    }

    if (!lerCPFBusca(cpf))
        return 0;

    int indice = localizarPacienteCPF(pacientes, totalPacientes, cpf);
    if (indice == -1)
    {
        printf("Paciente nao encontrado.\n");
        return 0;
    }

    // Trabalhar em uma copia evita alterar o cadastro antes de confirmar.
    struct paciente atualizado = pacientes[indice];
    printf("\nPaciente: %s\n", pacientes[indice].nome);

    int opcao = lerInteiroValido(
        "\n=== ALTERAR CADASTRO ==="
        "\n1. Alterar nome"
        "\n2. Alterar idade e unidade"
        "\n3. Alterar sintomas"
        "\n4. Alterar setor"
        "\n5. Atualizar classificacao e prioridade"
        "\n0. Cancelar"
        "\nEscolha: ", 0, 5);

    switch (opcao)
    {
    case 1:
        if (!lerTextoObrigatorio("Novo nome: ", atualizado.nome,
                                 sizeof(atualizado.nome)))
            return 0;
        if (strcmp(atualizado.nome, pacientes[indice].nome) == 0)
        {
            printf("O nome ja possui esse valor.\n");
            return 0;
        }
        break;

    case 2:
    {
        int unidade = lerInteiroValido("Unidade (1-Anos; 2-Meses): ", 1, 2);
        int idade = lerInteiroValido("Nova idade: ", 1,
                                      unidade == ANOS ? 120 : 11);
        if (unidade == pacientes[indice].unidade_idade &&
            idade == pacientes[indice].idade)
        {
            printf("A idade ja possui esse valor.\n");
            return 0;
        }
        atualizado.unidade_idade = unidade;
        atualizado.idade = idade;
        break;
    }

    case 3:
        if (!lerTextoObrigatorio("Novos sintomas: ", atualizado.sintomas,
                                 sizeof(atualizado.sintomas)))
            return 0;
        if (strcmp(atualizado.sintomas, pacientes[indice].sintomas) == 0)
        {
            printf("Os sintomas ja possuem esse valor.\n");
            return 0;
        }
        break;

    case 4:
        if (pacientes[indice].status != AGUARDANDO)
        {
            printf("Setor so pode ser alterado enquanto aguarda.\n");
            return 0;
        }
        atualizado.setor = lerInteiroValido("Novo setor (1 a 4): ", 1, 4);
        if (atualizado.setor == pacientes[indice].setor)
        {
            printf("O setor ja possui esse valor.\n");
            return 0;
        }
        break;

    case 5:
    {
        if (pacientes[indice].status != AGUARDANDO)
        {
            printf("Triagem so pode ser alterada enquanto aguarda.\n");
            return 0;
        }
        int novaClassificacao = lerInteiroValido(
            "Nova classificacao (1 a 3): ", 1, 3);
        atualizado.classificacao = novaClassificacao;
        atualizado.prioridade = novaClassificacao;
        if (atualizado.classificacao == pacientes[indice].classificacao &&
            atualizado.prioridade == pacientes[indice].prioridade)
        {
            printf("A triagem ja possui esse valor.\n");
            return 0;
        }
        break;
    }

    case 0:
        printf("Alteracao cancelada.\n");
        return 0;

    default:
        return 0;
    }

    int confirmar = lerInteiroValido(
        "Confirmar alteracao? 1-Sim 0-Nao: ", 0, 1);
    if (confirmar == 0)
    {
        printf("Alteracao cancelada.\n");
        return 0;
    }

    pacientes[indice] = atualizado;
    printf("Cadastro atualizado com sucesso!\n");
    return 1;
}

// EXCLUIR CADASTRO - mantida a logica do codigo do Git
int excluirCadastro(
    struct paciente **pacientes,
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

    int indice = localizarPacienteCPF(*pacientes, *totalPacientes, cpf);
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
        "Confirmar exclusao? 1-Sim 0-Nao: ", 0, 1);

    if (confirmar == 0)
    {
        printf("Exclusao cancelada.\n");
        return 0;
    }

    for (int i = indice; i < *totalPacientes - 1; i++)
    {
        (*pacientes)[i] = (*pacientes)[i + 1];
    }

    (*totalPacientes)--;

    if (*totalPacientes == 0)
    {
        free(*pacientes);
        *pacientes = NULL;
        *capacidadePacientes = 0;
    }
    else if (*capacidadePacientes > *totalPacientes)
    {
        struct paciente *temp = realloc(
            *pacientes, (*totalPacientes) * sizeof(struct paciente));

        if (temp != NULL)
        {
            *pacientes = temp;
            *capacidadePacientes = *totalPacientes;
        }
    }

    printf("Cadastro excluido com sucesso!\n");
    return 1;
}
