#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "requisicao.h"

typedef struct Node {
    Paciente dados;    
    struct Node* prox;   
} Node;

struct Requisicao {
    Node* inicio;
    Node* fim;
    int qtd;
};

Requisicao* criarRequisicao() {

    Requisicao* r = (Requisicao*) malloc(sizeof(Requisicao));
    if (r != NULL) {
        r->inicio = NULL;
        r->fim = NULL;
        r->qtd = 0;
    }
    return r;
}

void destruirRequisicao(Requisicao** r) {
    if (r == NULL || *r == NULL) return;

    Requisicao* req = *r;
    Node* atual = req->inicio;
    
    while (atual != NULL) {
        Node* temp = atual;
        atual = atual->prox;
        free(temp);
    }

    free(req);
    *r = NULL; 
}


int inserirPaciente(Requisicao* r, Paciente* p) {
    if (r == NULL || p == NULL) return 0;

    Node* novo = (Node*) malloc(sizeof(Node));
    if (novo == NULL) return 0;
    
    novo->dados = *p; 
    novo->prox = NULL;

    if (r->fim == NULL) {

        r->inicio = novo;
        r->fim = novo;
    } else {

        r->fim->prox = novo;
        r->fim = novo;
    }

    r->qtd++;
    return 1;
}

int removerPaciente(Requisicao* r, Paciente* out) {
    if (r == NULL || r->inicio == NULL) return 0;

    Node* temp = r->inicio;
    
    if (out != NULL) {
        *out = temp->dados;
    }

    r->inicio = temp->prox;

    if (r->inicio == NULL) {
        r->fim = NULL;
    }

    free(temp);
    r->qtd--;

    return 1;
}

void imprimirRequisicao(Requisicao* r) {
    if (r == NULL) {
        printf("Requisicao invalida.\n");
        return;
    }

    printf("--- Estado da Requisicao de Pacientes (Total: %d) ---\n", r->qtd);
    Node* atual = r->inicio;
    int pos = 1;
    while (atual != NULL) {
        printf("%d. [ID: %d] Nome: %s, Idade: %d, Prioridade: %d\n", 
               pos++, 
               atual->dados.id, 
               atual->dados.nome, 
               atual->dados.idade, 
               atual->dados.prioridade);
        atual = atual->prox;
    }
}
