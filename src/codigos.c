#include <stdio.h>
#include <string.h>
#include "codigos.h"
#include "atendimentos.h"

int proximaFicha = 1;

void normalizarCodigoFicha(char codigo[])
{
    if (codigo[0] >= 'a' && codigo[0] <= 'z') codigo[0] = codigo[0] - 'a' + 'A';
}

int numeroCodigoFicha(const char codigo[])
{
    int tamanho = (int)strlen(codigo);
    if (tamanho < 4 || tamanho > 10) return 0;
    if (codigo[0] != 'N' && codigo[0] != 'P' && codigo[0] != 'R') return 0;
    int numero = 0;
    for (int i = 1; i < tamanho; i++)
    {
        if (codigo[i] < '0' || codigo[i] > '9') return 0;
        numero = numero * 10 + codigo[i] - '0';
    }
    return numero;
}

int gerarCodigoFicha(char codigo[], int prioridade, int retorno)
{
    if (proximaFicha < 1 || proximaFicha >= 1000000000)
    {
        printf("Nao foi possivel gerar outra ficha. Limite da numeracao atingido.\n");
        return 0;
    }
    char prefixo = 'N';
    if (prioridade == EMERGENCIA || prioridade == URGENTE) prefixo = 'P';
    if (retorno) prefixo = 'R';
    snprintf(codigo, 16, "%c%03d", prefixo, proximaFicha);
    proximaFicha++;
    return 1;
}

int localizarPacienteIdentificador(const char texto[], const struct paciente lista[], int quantidade)
{
    char codigo[64];
    if (strlen(texto) >= sizeof codigo) return -1;
    strcpy(codigo, texto);
    normalizarCodigoFicha(codigo);
    for (int i = 0; i < quantidade; i++)
    {
        if (strcmp(lista[i].codigo_paciente, texto) == 0 || strcmp(lista[i].ficha, codigo) == 0) return i;
    }
    for (int i = 0; i < totalAtendimentos; i++)
    {
        if (strcmp(atendimentos[i].ficha, codigo) == 0)
        {
            for (int j = 0; j < quantidade; j++)
            {
                if (strcmp(lista[j].codigo_paciente, atendimentos[i].codigo_paciente) == 0) return j;
            }
        }
    }
    return -1;
}
