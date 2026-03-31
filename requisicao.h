#ifndef REQUISICAO_H
#define REQUISICAO_H

typedef struct {
    int id;
    char nome[50];
    int idade;
    int prioridade; 
} Paciente;

typedef struct Requisicao Requisicao;
Requisicao* criarRequisicao();

void destruirRequisicao(Requisicao** r);

int inserirPaciente(Requisicao* r, Paciente* p);

int removerPaciente(Requisicao* r, Paciente* out);

void imprimirRequisicao(Requisicao* r);

#endif
