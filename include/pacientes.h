#ifndef SPA_PACIENTES
#define SPA_PACIENTES
#include "estruturas.h"
extern struct paciente *pacientes;
extern int totalPacientes;
extern int capacidadePacientes;
void cadastrarPaciente(void);
void listarPaciente(const struct paciente pacientes[], int quantidade);
void buscarPaciente(void);
void gerenciarCadastro(void);
void registrarRetorno(void);
int alterarCadastro(struct paciente pacientes[], int totalPacientes);
int excluirCadastro(struct paciente **pacientes, int *totalPacientes, int *capacidadePacientes);
#endif
