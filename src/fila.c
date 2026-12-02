
#include <stdio.h>
#include <stdlib.h>
#include "estruturas.h"
#include "atendimentos.h"
#include "pacientes.h"
#include "interface.h"
#include "codigos.h"

// Variaveis utilizadas pelo cadastro da equipe
extern struct paciente *pacientes;
extern int totalPacientes;

// Verifica a preferencia por idade
static int preferenciaIdade(int indice)
{
    if (pacientes[indice].unidade_idade == MESES)
        return 1;

    if (pacientes[indice].unidade_idade == ANOS && pacientes[indice].idade >= 60)
        return 1;

    return 0;
}

// Verifica qual paciente vem primeiro
int vemAntes(int indiceA, int indiceB)
{
    if (pacientes[indiceA].prioridade != pacientes[indiceB].prioridade)
        return pacientes[indiceA].prioridade < pacientes[indiceB].prioridade;

    int prefA = preferenciaIdade(indiceA);
    int prefB = preferenciaIdade(indiceB);

    if (prefA != prefB)
        return prefA > prefB;

    if (pacientes[indiceA].unidade_idade == ANOS &&
        pacientes[indiceB].unidade_idade == ANOS &&
        pacientes[indiceA].idade >= 60 &&
        pacientes[indiceB].idade >= 60 &&
        pacientes[indiceA].idade != pacientes[indiceB].idade)
        return pacientes[indiceA].idade > pacientes[indiceB].idade;

    return pacientes[indiceA].ordem_chegada < pacientes[indiceB].ordem_chegada;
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
    printf("0. Voltar\n");

    setor = lerInteiroValido("Setor: ", 0, 4);
    if (setor == 0) return;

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
               vemAntes(atual, fila[j]))
        {
            fila[j + 1] = fila[j];
            j--;
        }

        fila[j + 1] = atual;
    }

    // Mostra os pacientes na ordem correta
    const char *nomeSetor = "Nao informado";
    if (setor == CLINICA_GERAL)
    {
        nomeSetor = "Clinica geral";
    }
    else if (setor == PEDIATRIA)
    {
        nomeSetor = "Pediatria";
    }
    else if (setor == ORTOPEDIA)
    {
        nomeSetor = "Ortopedia";
    }
    else if (setor == SETOR_EMERGENCIA)
    {
        nomeSetor = "Emergencia";
    }
    printf("\n=== FILA: %s ===\n", nomeSetor);

    if (quantidade == 0)
        printf("Nenhum paciente aguardando.\n");

    for (int i = 0; i < quantidade; i++)
    {
        int pos = fila[i];

        printf("\nPosicao: %d\n", i + 1);
        printf("Ficha: %s\n", pacientes[pos].ficha);
        printf("Nome: %s\n", pacientes[pos].nome);
        printf("CPF: %s\n",
               pacientes[pos].codigo_paciente);
        const char *nomePrioridade = "Nao informado";
        if (pacientes[pos].prioridade == EMERGENCIA)
        {
            nomePrioridade = "Emergencia";
        }
        else if (pacientes[pos].prioridade == URGENTE)
        {
            nomePrioridade = "Urgente";
        }
        else if (pacientes[pos].prioridade == POUCO_URGENTE)
        {
            nomePrioridade = "Pouco urgente";
        }
        printf("Prioridade: %s\n", nomePrioridade);
        printf("Ordem de chegada: %d\n",
               pacientes[pos].ordem_chegada);
    }

    free(fila);
}
