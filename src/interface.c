#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"

void limparTela(void)
{
    system("cls");
}

void limparBuffer(void)
{
    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF)
    {
    }
}

void pausarTela(void)
{
    printf("Pressione Enter para voltar...");
    fflush(stdout);
    limparBuffer();
}

int lerInteiroValido(const char *mensagem, int min, int max)
{
    int valor;
    char entrada[100];
    char sobra;
    while (1)
    {
        printf("%s", mensagem);
        fflush(stdout);
        if (fgets(entrada, sizeof entrada, stdin) == NULL)
        {
            exit(0);
        }
        if (strchr(entrada, '\n') == NULL && !feof(stdin))
        {
            limparBuffer();
            printf("Entrada muito longa.\n");
            continue;
        }
        if (sscanf(entrada, "%9d %c", &valor, &sobra) == 1)
        {
            if (valor >= min && valor <= max)
            {
                return valor;
            }
        }
        printf("Opcao invalida.\n");
    }
}
