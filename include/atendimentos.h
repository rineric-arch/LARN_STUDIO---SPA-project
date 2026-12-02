#ifndef SPA_ATENDIMENTOS
#define SPA_ATENDIMENTOS
#include "estruturas.h"
extern struct atendimento *atendimentos;
extern int totalAtendimentos;
extern int capacidadeAtendimentos;
void filadeEspera(void);
int vemAntes(int indiceA, int indiceB);
void gerenciarAtendimento(void);
void iniciarAtendimento(void);
void finalizarAtendimento(void);
void historicodeAtendimento(void);
void mostrarAtendimento(int indice);
#endif
