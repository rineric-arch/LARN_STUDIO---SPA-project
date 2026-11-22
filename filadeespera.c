
#include <stdio.h>
#include <stdlib.h>
#include "estruturas.h"
#include "atendimentos.h"

// Variaveis utilizadas pelo cadastro da equipe
extern Paciente *pacientes;
extern int totalPacientes;

// Verifica a preferencia por idade
static int preferenciaIdade(Paciente *p)
{
    if (p->unidade_idade == MESES)
        return 1;

    if (p->unidade_idade == ANOS && p->idade >= 60)
        return 1;

    return 0;
}

// Verifica qual paciente vem primeiro
static int vemAntes(Paciente *a, Paciente *b)
{
    if (a->prioridade != b->prioridade)
        return a->prioridade < b->prioridade;

    int prefA = preferenciaIdade(a);
    int prefB = preferenciaIdade(b);

    if (prefA != prefB)
        return prefA > prefB;

    if (a->unidade_idade == ANOS &&
        b->unidade_idade == ANOS &&
        a->idade >= 60 &&
        b->idade >= 60 &&
        a->idade != b->idade)
        return a->idade > b->idade;

    return a->ordem_chegada < b->ordem_chegada;
}

// Funcao da fila de espera
void filadeEspera(void)
{
    int setor;
    int quantidade = 0;

    printf("\n=== FILA DE ESPERA ===\n");
    printf("1. Clinica Geral\n");
    printf("2. Pediatria\n");
    printf("3. Ortopedia\n");
    printf("4. Emergencia\n");
    printf("Escolha o setor: ");

    if (scanf("%d", &setor) != 1) {
        printf("Entrada invalida!\n");
        return;
    }

    if (setor < 1 || setor > 4) {
        printf("Setor invalido!\n");
        return;
    }

    if (totalPacientes <= 0 || pacientes == NULL) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }

    int *fila = malloc(totalPacientes * sizeof(int));

    if (fila == NULL) {
        printf("Erro de memoria!\n");
        return;
    }

    // Seleciona os pacientes aguardando no setor
    for (int i = 0; i < totalPacientes; i++)
    {
        if (pacientes[i].status == AGUARDANDO &&
            pacientes[i].setor == setor)
        {
            fila[quantidade] = i;
            quantidade++;
        }
    }

    // Ordena a fila
    for (int i = 1; i < quantidade; i++)
    {
        int atual = fila[i];
        int j = i - 1;

        while (j >= 0 &&
               vemAntes(&pacientes[atual],
                        &pacientes[fila[j]]))
        {
            fila[j + 1] = fila[j];
            j--;
        }

        fila[j + 1] = atual;
    }

    // Mostra os pacientes na ordem correta
    printf("\n=== FILA DO SETOR %d ===\n", setor);

    if (quantidade == 0)
        printf("Nenhum paciente aguardando.\n");

    for (int i = 0; i < quantidade; i++)
    {
        int pos = fila[i];

        printf("\nPosicao: %d\n", i + 1);
        printf("Nome: %s\n", pacientes[pos].nome);
        printf("CPF: %s\n",
               pacientes[pos].codigo_paciente);
        printf("Prioridade: %d\n",
               pacientes[pos].prioridade);
        printf("Ordem de chegada: %d\n",
               pacientes[pos].ordem_chegada);
    }

    free(fila);
}
