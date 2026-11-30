#ifndef SPA_CODIGOS_H
#define SPA_CODIGOS_H
#include "estruturas.h"
extern int proximaFicha;
int gerarCodigoFicha(char codigo[], int prioridade, int retorno);
int numeroCodigoFicha(const char codigo[]);
void normalizarCodigoFicha(char codigo[]);
int localizarPacienteIdentificador(const char texto[], const struct paciente lista[], int quantidade);
#endif
