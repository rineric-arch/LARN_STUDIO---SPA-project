#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    printf("Digite o CPF do paciente ou 0 para voltar: ");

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
    if (strcmp(entrada, "0") == 0)
    {
        printf("Operacao cancelada.\n");
        return 0;
    }
    if (entrada[0] == '\0')
    {
        printf("Erro: Este campo nao pode ficar em branco!\n");
        return 0;
    }
    if (strlen(entrada) != 11)
    {
        printf("CPF deve possuir 11 digitos.\n");
        return 0;
    }
    for (int i = 0; i < 11; i++)
    {
        if (entrada[i] < '0' || entrada[i] > '9')
        {
            printf("CPF deve conter somente numeros.\n");
            return 0;
        }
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
    printf("(0 para cancelar): ");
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

    if (strcmp(entrada, "0") == 0)
    {
        printf("Alteracao cancelada.\n");
        return 0;
    }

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
    if (strlen(entrada) >= capacidade)
    {
        printf("Erro: Texto excede o tamanho permitido.\n");
        return 0;
    }

    int inicio = 0;
    while (entrada[inicio] == ' ' || entrada[inicio] == '\t') inicio++;
    if (inicio > 0) memmove(entrada, entrada + inicio, strlen(entrada + inicio) + 1);
    int fim = (int)strlen(entrada);
    while (fim > 0 && (entrada[fim - 1] == ' ' || entrada[fim - 1] == '\t'))
    {
        entrada[--fim] = 0;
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
        {
            int temLetra = 0;
            for (int i = 0; atualizado.nome[i] != 0; i++)
            {
                unsigned char letra = (unsigned char)atualizado.nome[i];
                if ((letra >= 'A' && letra <= 'Z') ||
                    (letra >= 'a' && letra <= 'z') || letra >= 128)
                {
                    temLetra = 1;
                }
                else if (letra != ' ' && letra != '-' && letra != '\'')
                {
                    printf("Nome invalido. Use letras, espacos, hifen ou apostrofo.\n");
                    return 0;
                }
            }
            if (!temLetra)
            {
                printf("Nome deve possuir letras.\n");
                return 0;
            }
        }
        if (strcmp(atualizado.nome, pacientes[indice].nome) == 0)
        {
            printf("O nome ja possui esse valor.\n");
            return 0;
        }
        break;

    case 2:
    {
        int unidade = lerInteiroValido("Unidade (1-Anos; 2-Meses; 0-Cancelar): ", 0, 2);
        if (unidade == 0) return 0;
        int idade;
        if (unidade == ANOS)
            idade = lerInteiroValido("Nova idade em anos (0 a 150): ", 0, 150);
        else
            idade = lerInteiroValido("Nova idade em meses (0 a 215): ", 0, 215);
        if (unidade == pacientes[indice].unidade_idade &&
            idade == pacientes[indice].idade)
        {
            printf("A idade ja possui esse valor.\n");
            return 0;
        }
        if (unidade == MESES || idade < 18)
        {
            if (pacientes[indice].setor != PEDIATRIA &&
                pacientes[indice].status != AGUARDANDO)
            {
                printf("A mudanca exige encaminhamento para pediatria. So e permitida enquanto aguarda.\n");
                return 0;
            }
            atualizado.setor = PEDIATRIA;
            printf("Paciente encaminhado para o setor Pediatrico.\n");
        }
        else if (pacientes[indice].setor == PEDIATRIA)
        {
            if (pacientes[indice].status != AGUARDANDO)
            {
                printf("A mudanca para adulto exige outro setor. So e permitida enquanto aguarda.\n");
                return 0;
            }
            printf("Escolha o setor para o paciente adulto:\n");
            printf("1. Clinica geral\n2. Ortopedia\n3. Emergencia\n0. Cancelar\n");
            int opcaoSetor = lerInteiroValido("Novo setor: ", 0, 3);
            if (opcaoSetor == 0) return 0;
            if (opcaoSetor == 1) atualizado.setor = CLINICA_GERAL;
            else if (opcaoSetor == 2) atualizado.setor = ORTOPEDIA;
            else atualizado.setor = SETOR_EMERGENCIA;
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
        if (pacientes[indice].unidade_idade == MESES || pacientes[indice].idade < 18)
        {
            printf("Menores de 18 anos devem permanecer na Pediatria.\n");
            return 0;
        }
     {
        printf("[1]Clinica geral\n[2]Ortopedia\n[3]Emergencia\n[0]Cancelar\n");
        int opcaoSetor = lerInteiroValido("Novo setor: ", 0, 3);
        if (opcaoSetor == 0) return 0;

         if (opcaoSetor == 1) {
                atualizado.setor = CLINICA_GERAL;
             }
         else if (opcaoSetor == 2) {
                 atualizado.setor = ORTOPEDIA;
             }
         else {
                 atualizado.setor = SETOR_EMERGENCIA;
             }
    }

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
            "Nova classificacao (1-Vermelha/Emergencia; 2-Amarela/Urgente; 3-Verde/Pouco urgente; 0-Cancelar): ", 0, 3);
        if (novaClassificacao == 0) return 0;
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
