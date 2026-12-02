#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "codigos.h"
#include "arquivos.h"
#include "estruturas.h"
#include "pacientes.h"
#include "atendimentos.h"

#define FORMATO_FICHAS -20261129

static int podeSalvar = 1;
static int formatoPacientes = 0;
static int formatoAtendimentos = 0;
static int sequenciaLida = 1;

struct pacienteAntigo {

    char nome [200];
    char codigo_paciente[15]; 
    int idade;
    int unidade_idade; 
    char sintomas [400];
    int setor;
    int classificacao; 
    int prioridade; 
    int ordem_chegada;
    int status;
};

struct atendimentoAntigo {

    int codigo;
    char codigo_paciente[15]; 
    int idade;
    int unidade_idade; 
    char data[11];
    char sintomas[400];
    int setor;
    int classificacao; 
    int prioridade; 
    int turno;
    int duracao; 
    int status; 
    time_t inicio;
    time_t fim;
};


static int arquivoExiste(const char nome[])
{
    FILE *arquivo = fopen(nome, "rb");
    if (arquivo != NULL)
    {
        fclose(arquivo);
        return 1;
    }
    if (errno == ENOENT) return 0;
    return -1;
}

static int salvarPacientes(void)
{
    FILE *arquivo = fopen("pacientes.dat.tmp", "wb");
    if (arquivo == NULL)
    {
        printf("O arquivo de pacientes nao pode ser gravado.\n");
        return 0;
    }
    int formato = FORMATO_FICHAS;
    if (fwrite(&formato, sizeof(int), 1, arquivo) != 1 ||
        fwrite(&proximaFicha, sizeof(int), 1, arquivo) != 1 ||
        fwrite(&totalPacientes, sizeof(int), 1, arquivo) != 1 ||
        (totalPacientes > 0 && fwrite(pacientes, sizeof(struct paciente),
        totalPacientes, arquivo) != (size_t)totalPacientes))
    {
        printf("Erro ao gravar os pacientes.\n");
        fclose(arquivo);
        return 0;
    }
    if (fclose(arquivo) != 0)
    {
        printf("Erro ao finalizar a gravacao dos pacientes.\n");
        return 0;
    }
    return 1;
}

static int salvarAtendimentos(void)
{
    FILE *arquivo = fopen("atendimentos.dat.tmp", "wb");
    if (arquivo == NULL)
    {
        printf("O arquivo de atendimentos nao pode ser gravado.\n");
        return 0;
    }
    int formato = FORMATO_FICHAS;
    if (fwrite(&formato, sizeof(int), 1, arquivo) != 1 ||
        fwrite(&totalAtendimentos, sizeof(int), 1, arquivo) != 1 ||
        (totalAtendimentos > 0 && fwrite(atendimentos, sizeof(struct atendimento),
        totalAtendimentos, arquivo) != (size_t)totalAtendimentos))
    {
        printf("Erro ao gravar os atendimentos.\n");
        fclose(arquivo);
        return 0;
    }
    if (fclose(arquivo) != 0)
    {
        printf("Erro ao finalizar a gravacao dos atendimentos.\n");
        return 0;
    }
    return 1;
}

static int carregarPacientes(FILE *arquivo, struct paciente **dados, int *quantidade)
{
    int primeiro;
    if (fread(&primeiro, sizeof(int), 1, arquivo) != 1) return 0;
    formatoPacientes = 0;
    if (primeiro == FORMATO_FICHAS)
    {
        formatoPacientes = 1;
        if (fread(&sequenciaLida, sizeof(int), 1, arquivo) != 1 || sequenciaLida < 1 || sequenciaLida > 1000000000) return 0;
        if (fread(quantidade, sizeof(int), 1, arquivo) != 1) return 0;
    }
    else *quantidade = primeiro;
    if (*quantidade < 0) return 0;
    long inicioDados = ftell(arquivo);
    if (inicioDados < 0 || fseek(arquivo, 0, SEEK_END) != 0) return 0;
    long fimDados = ftell(arquivo);
    size_t tamanho = sizeof(struct pacienteAntigo);
    if (formatoPacientes) tamanho = sizeof(struct paciente);
    if (fimDados < inicioDados || (size_t)(fimDados - inicioDados) / tamanho != (size_t)*quantidade ||
        (size_t)(fimDados - inicioDados) % tamanho != 0 || fseek(arquivo, inicioDados, SEEK_SET) != 0) return 0;
    if (*quantidade == 0) return 1;
    if ((size_t)*quantidade > (size_t)-1 / sizeof(struct paciente)) return 0;
    *dados = calloc((size_t)*quantidade, sizeof(struct paciente));
    if (*dados == NULL) return 0;
    if (formatoPacientes) return fread(*dados, sizeof(struct paciente), *quantidade, arquivo) == (size_t)*quantidade;
    for (int i = 0; i < *quantidade; i++)
    {
        struct pacienteAntigo antigo;
        if (fread(&antigo, sizeof antigo, 1, arquivo) != 1) return 0;
        if (memchr(antigo.nome, '\0', sizeof antigo.nome) == NULL) return 0;
        if (memchr(antigo.codigo_paciente, '\0', sizeof antigo.codigo_paciente) == NULL) return 0;
        if (memchr(antigo.sintomas, '\0', sizeof antigo.sintomas) == NULL) return 0;
        strcpy((*dados)[i].nome, antigo.nome);
        strcpy((*dados)[i].codigo_paciente, antigo.codigo_paciente);
        (*dados)[i].idade = antigo.idade;
        (*dados)[i].unidade_idade = antigo.unidade_idade;
        strcpy((*dados)[i].sintomas, antigo.sintomas);
        (*dados)[i].setor = antigo.setor;
        (*dados)[i].classificacao = antigo.classificacao;
        (*dados)[i].prioridade = antigo.prioridade;
        (*dados)[i].ordem_chegada = antigo.ordem_chegada;
        (*dados)[i].status = antigo.status;
    }
    return 1;
}

static int carregarAtendimentos(FILE *arquivo, struct atendimento **dados, int *quantidade)
{
    int primeiro;
    if (fread(&primeiro, sizeof(int), 1, arquivo) != 1) return 0;
    formatoAtendimentos = 0;
    if (primeiro == FORMATO_FICHAS)
    {
        formatoAtendimentos = 1;
        
        if (fread(quantidade, sizeof(int), 1, arquivo) != 1) return 0;
    }
    else *quantidade = primeiro;
    if (*quantidade < 0) return 0;
    long inicioDados = ftell(arquivo);
    if (inicioDados < 0 || fseek(arquivo, 0, SEEK_END) != 0) return 0;
    long fimDados = ftell(arquivo);
    size_t tamanho = sizeof(struct atendimentoAntigo);
    if (formatoAtendimentos) tamanho = sizeof(struct atendimento);
    if (fimDados < inicioDados || (size_t)(fimDados - inicioDados) / tamanho != (size_t)*quantidade ||
        (size_t)(fimDados - inicioDados) % tamanho != 0 || fseek(arquivo, inicioDados, SEEK_SET) != 0) return 0;
    if (*quantidade == 0) return 1;
    if ((size_t)*quantidade > (size_t)-1 / sizeof(struct atendimento)) return 0;
    *dados = calloc((size_t)*quantidade, sizeof(struct atendimento));
    if (*dados == NULL) return 0;
    if (formatoAtendimentos) return fread(*dados, sizeof(struct atendimento), *quantidade, arquivo) == (size_t)*quantidade;
    for (int i = 0; i < *quantidade; i++)
    {
        struct atendimentoAntigo antigo;
        if (fread(&antigo, sizeof antigo, 1, arquivo) != 1) return 0;
        if (memchr(antigo.codigo_paciente, '\0', sizeof antigo.codigo_paciente) == NULL) return 0;
        if (memchr(antigo.data, '\0', sizeof antigo.data) == NULL) return 0;
        if (memchr(antigo.sintomas, '\0', sizeof antigo.sintomas) == NULL) return 0;
        (*dados)[i].codigo = antigo.codigo;
        strcpy((*dados)[i].codigo_paciente, antigo.codigo_paciente);
        (*dados)[i].idade = antigo.idade;
        (*dados)[i].unidade_idade = antigo.unidade_idade;
        strcpy((*dados)[i].data, antigo.data);
        strcpy((*dados)[i].sintomas, antigo.sintomas);
        (*dados)[i].setor = antigo.setor;
        (*dados)[i].classificacao = antigo.classificacao;
        (*dados)[i].prioridade = antigo.prioridade;
        (*dados)[i].turno = antigo.turno;
        (*dados)[i].duracao = antigo.duracao;
        (*dados)[i].status = antigo.status;
        (*dados)[i].inicio = antigo.inicio;
        (*dados)[i].fim = antigo.fim;
    }
    return 1;
}

static int guardarCopiaAntiga(const char origem[], const char destino[])
{
    int existe = arquivoExiste(destino);
    if (existe == 1) return 1;
    if (existe != 0) return 0;
    FILE *entrada = fopen(origem, "rb");
    if (entrada == NULL) return 0;
    FILE *saida = fopen(destino, "wb");
    if (saida == NULL) { fclose(entrada); return 0; }
    char bloco[4096];
    size_t quantidade;
    int sucesso = 1;
    while ((quantidade = fread(bloco, 1, sizeof bloco, entrada)) > 0)
    {
        if (fwrite(bloco, 1, quantidade, saida) != quantidade) { sucesso = 0; break; }
    }
    if (ferror(entrada)) sucesso = 0;
    if (fclose(entrada) != 0) sucesso = 0;
    if (fclose(saida) != 0) sucesso = 0;
    if (!sucesso) remove(destino);
    return sucesso;
}

static int prepararFichas(struct paciente lista[], int quantidade,
                         struct atendimento historico[], int quantidadeHistorico)
{
    int sequenciaAnterior = proximaFicha;
    if (formatoPacientes != formatoAtendimentos) return 0;
    if (!formatoPacientes)
    {
        proximaFicha = 1;
        for (int i = 0; i < quantidadeHistorico; i++)
        {
            int retorno = 0;
            for (int j = 0; j < i; j++)
                if (strcmp(historico[i].codigo_paciente, historico[j].codigo_paciente) == 0) retorno = 1;
            if (!gerarCodigoFicha(historico[i].ficha, historico[i].prioridade, retorno))
            { proximaFicha = sequenciaAnterior; return 0; }
            historico[i].codigo = numeroCodigoFicha(historico[i].ficha);
        }
        for (int i = 0; i < quantidade; i++)
        {
            int ultimo = -1;
            for (int j = 0; j < quantidadeHistorico; j++)
                if (strcmp(lista[i].codigo_paciente, historico[j].codigo_paciente) == 0) ultimo = j;
            if (ultimo >= 0 && lista[i].status != AGUARDANDO)
                strcpy(lista[i].ficha, historico[ultimo].ficha);
            else if (!gerarCodigoFicha(lista[i].ficha, lista[i].prioridade, ultimo >= 0))
            { proximaFicha = sequenciaAnterior; return 0; }
        }
        if (!guardarCopiaAntiga("pacientes.dat", "pacientes.v1.dat") ||
            !guardarCopiaAntiga("atendimentos.dat", "atendimentos.v1.dat"))
        { proximaFicha = sequenciaAnterior; return 0; }
        printf("Dados antigos recuperados com fichas. Copias originais preservadas em .v1.dat.\n");
        return 1;
    }
    for (int i = 0; i < quantidade; i++)
    {
        if (memchr(lista[i].ficha, '\0', sizeof lista[i].ficha) == NULL ||
            memchr(lista[i].codigo_paciente, '\0', sizeof lista[i].codigo_paciente) == NULL) return 0;
        int numero = numeroCodigoFicha(lista[i].ficha);
        if (numero == 0 || numero >= sequenciaLida) return 0;
        for (int j = 0; j < i; j++)
            if (numero == numeroCodigoFicha(lista[j].ficha)) return 0;
    }
    for (int i = 0; i < quantidadeHistorico; i++)
    {
        if (memchr(historico[i].ficha, '\0', sizeof historico[i].ficha) == NULL ||
            memchr(historico[i].codigo_paciente, '\0', sizeof historico[i].codigo_paciente) == NULL) return 0;
        int numero = numeroCodigoFicha(historico[i].ficha);
        if (numero == 0 || numero >= sequenciaLida) return 0;
        for (int j = 0; j < i; j++)
            if (numero == numeroCodigoFicha(historico[j].ficha)) return 0;
        for (int j = 0; j < quantidade; j++)
            if (numero == numeroCodigoFicha(lista[j].ficha) &&
                (strcmp(historico[i].ficha, lista[j].ficha) != 0 ||
                 strcmp(historico[i].codigo_paciente, lista[j].codigo_paciente) != 0)) return 0;
    }
    proximaFicha = sequenciaLida;
    return 1;
}

void carregarDados(void)
{
    podeSalvar = 0;
    int existePacientes = arquivoExiste("pacientes.dat");
    int existeAtendimentos = arquivoExiste("atendimentos.dat");
    if (arquivoExiste("pacientes.dat.bak") != 0 ||
        arquivoExiste("atendimentos.dat.bak") != 0)
    {
        printf("Existe uma copia de seguranca de uma gravacao interrompida. Os arquivos foram preservados; confira as copias antes de continuar.\n");
        return;
    }
    if (existePacientes == 0 && existeAtendimentos == 0)
    {
        podeSalvar = 1;
        return;
    }
    if (existePacientes != 1 || existeAtendimentos != 1)
    {
        printf("Nao foi possivel abrir os dois arquivos de dados. Nenhum registro foi carregado.\n");
        return;
    }
    FILE *arquivoPacientes = fopen("pacientes.dat", "rb");
    FILE *arquivoAtendimentos = fopen("atendimentos.dat", "rb");
    if (arquivoPacientes == NULL || arquivoAtendimentos == NULL)
    {
        if (arquivoPacientes != NULL) fclose(arquivoPacientes);
        if (arquivoAtendimentos != NULL) fclose(arquivoAtendimentos);
        printf("Erro ao abrir os arquivos para leitura.\n");
        return;
    }
    struct paciente *pacientesCarregados = NULL;
    struct atendimento *atendimentosCarregados = NULL;
    int quantidadePacientes = 0, quantidadeAtendimentos = 0;
    int leituraPacientes = carregarPacientes(arquivoPacientes, &pacientesCarregados, &quantidadePacientes);
    int leituraAtendimentos = carregarAtendimentos(arquivoAtendimentos, &atendimentosCarregados, &quantidadeAtendimentos);
    int fechouPacientes = fclose(arquivoPacientes);
    int fechouAtendimentos = fclose(arquivoAtendimentos);
    if (!leituraPacientes || !leituraAtendimentos || fechouPacientes != 0 || fechouAtendimentos != 0)
    {
        free(pacientesCarregados);
        free(atendimentosCarregados);
        printf("Falha na recuperacao. Os dados anteriores foram preservados e a gravacao foi bloqueada nesta execucao.\n");
        return;
    }
    if (!prepararFichas(pacientesCarregados, quantidadePacientes, atendimentosCarregados, quantidadeAtendimentos))
    {
        free(pacientesCarregados);
        free(atendimentosCarregados);
        printf("Fichas invalidas ou falha na copia dos dados antigos. Gravacao bloqueada.\n");
        return;
    }
    free(pacientes);
    free(atendimentos);
    pacientes = pacientesCarregados;
    atendimentos = atendimentosCarregados;
    totalPacientes = capacidadePacientes = quantidadePacientes;
    totalAtendimentos = capacidadeAtendimentos = quantidadeAtendimentos;
    podeSalvar = 1;
}

static void restaurarArquivos(int copiaPacientes, int copiaAtendimentos)
{
    int falhou = 0;
    if (copiaPacientes && rename("pacientes.dat.bak", "pacientes.dat") != 0) falhou = 1;
    if (copiaAtendimentos && rename("atendimentos.dat.bak", "atendimentos.dat") != 0) falhou = 1;
    if (falhou)
    {
        podeSalvar = 0;
        printf("Nao foi possivel restaurar todos os arquivos. As copias .bak foram preservadas.\n");
    }
}

void salvarDados(void)
{
    if (!podeSalvar)
    {
        printf("Gravacao bloqueada: ocorreu uma falha na recuperacao. Os arquivos existentes nao foram sobrescritos.\n");
        return;
    }
    if (totalPacientes < 0 || totalAtendimentos < 0 ||
        (totalPacientes > 0 && pacientes == NULL) ||
        (totalAtendimentos > 0 && atendimentos == NULL))
    {
        printf("Dados em memoria invalidos. Gravacao cancelada.\n");
        return;
    }
    int existePacientes = arquivoExiste("pacientes.dat");
    int existeAtendimentos = arquivoExiste("atendimentos.dat");
    if (existePacientes < 0 || existeAtendimentos < 0 ||
        arquivoExiste("pacientes.dat.bak") != 0 || arquivoExiste("atendimentos.dat.bak") != 0)
    {
        printf("O arquivo nao pode ser gravado ou existe uma copia de seguranca pendente. Gravacao cancelada.\n");
        return;
    }
    if (!salvarPacientes() || !salvarAtendimentos())
    {
        remove("pacientes.dat.tmp");
        remove("atendimentos.dat.tmp");
        printf("Gravacao cancelada. Os arquivos anteriores foram preservados.\n");
        return;
    }
    if (existePacientes && rename("pacientes.dat", "pacientes.dat.bak") != 0)
    {
        printf("Erro ao preparar a copia de seguranca dos pacientes.\n");
        return;
    }
    if (existeAtendimentos && rename("atendimentos.dat", "atendimentos.dat.bak") != 0)
    {
        restaurarArquivos(existePacientes, 0);
        printf("Erro ao preparar a copia de seguranca dos atendimentos.\n");
        return;
    }
    if (rename("pacientes.dat.tmp", "pacientes.dat") != 0)
    {
        restaurarArquivos(existePacientes, existeAtendimentos);
        printf("Erro ao atualizar pacientes. Gravacao cancelada.\n");
        return;
    }
    if (rename("atendimentos.dat.tmp", "atendimentos.dat") != 0)
    {
        if (remove("pacientes.dat") != 0)
        {
            podeSalvar = 0;
            printf("Erro ao desfazer a gravacao. As copias .bak foram preservadas.\n");
            return;
        }
        restaurarArquivos(existePacientes, existeAtendimentos);
        printf("Erro ao atualizar atendimentos. Os dados anteriores foram restaurados.\n");
        return;
    }
    int removeuPacientes = 0, removeuAtendimentos = 0;
    if (existePacientes) removeuPacientes = remove("pacientes.dat.bak");
    if (existeAtendimentos) removeuAtendimentos = remove("atendimentos.dat.bak");
    if (removeuPacientes != 0 || removeuAtendimentos != 0)
    {
        podeSalvar = 0;
        printf("Dados salvos, mas nao foi possivel remover uma copia de seguranca. Confira os arquivos .bak antes da proxima execucao.\n");
        return;
    }
    printf("Pacientes e atendimentos salvos com sucesso.\n");
}

