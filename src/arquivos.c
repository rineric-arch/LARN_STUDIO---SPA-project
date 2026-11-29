#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "arquivos.h"
#include "estruturas.h"
#include "pacientes.h"
#include "atendimentos.h"

static int podeSalvar = 1;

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
    if (fwrite(&totalPacientes, sizeof(int), 1, arquivo) != 1 ||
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
    if (fwrite(&totalAtendimentos, sizeof(int), 1, arquivo) != 1 ||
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
    if (fread(quantidade, sizeof(int), 1, arquivo) != 1)
    {
        printf("Erro ao ler a quantidade de pacientes.\n");
        return 0;
    }
    if (*quantidade < 0)
    {
        printf("A quantidade e invalida; erro no arquivo.\n");
        return 0;
    }
    if (*quantidade == 0) return 1;
    if ((size_t)*quantidade > (size_t)-1 / sizeof(struct paciente)) return 0;
    *dados = malloc((size_t)*quantidade * sizeof(struct paciente));
    if (*dados == NULL)
    {
        printf("Erro ao reservar memoria para pacientes.\n");
        return 0;
    }
    if (fread(*dados, sizeof(struct paciente), *quantidade, arquivo) != (size_t)*quantidade)
    {
        printf("Erro ao ler os pacientes.\n");
        return 0;
    }
    return 1;
}

static int carregarAtendimentos(FILE *arquivo, struct atendimento **dados, int *quantidade)
{
    if (fread(quantidade, sizeof(int), 1, arquivo) != 1)
    {
        printf("Erro ao ler a quantidade de atendimentos.\n");
        return 0;
    }
    if (*quantidade < 0)
    {
        printf("A quantidade e invalida; erro no arquivo.\n");
        return 0;
    }
    if (*quantidade == 0) return 1;
    if ((size_t)*quantidade > (size_t)-1 / sizeof(struct atendimento)) return 0;
    *dados = malloc((size_t)*quantidade * sizeof(struct atendimento));
    if (*dados == NULL)
    {
        printf("Erro ao reservar memoria para atendimentos.\n");
        return 0;
    }
    if (fread(*dados, sizeof(struct atendimento), *quantidade, arquivo) != (size_t)*quantidade)
    {
        printf("Erro ao ler os atendimentos.\n");
        return 0;
    }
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
