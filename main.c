#include <stdio.h>
#include <string.h>
#include "requisicao.h"

int main() {
    printf("Iniciando o Sistema\n\n");
    
    Requisicao* triagem = criarRequisicao();
    if (triagem == NULL) {
        printf("Erro ao criar a requisicao.\n");
        return 1;
    }

    printf("inserindo 10 pacientes na triagem\n");

    char nomes[10][50] = {
        "Juan", "Gabriel", "André", "Julia", "Cassio",
        "Matheus", "Wendell", "Darlan", "Marcello", "Raquel"
    };

    for (int i = 0; i < 10; i++) {
        Paciente p;
        p.id = i + 1;
        strcpy(p.nome, nomes[i]);
        p.idade = 20 + i * 2; 
        p.prioridade = (i % 3) + 1;

        if (inserirPaciente(triagem, &p)) {
            printf("Paciente inserido: %s (ID %d)\n", p.nome, p.id);
        } else {
            printf("Erro ao inserir paciente %s.\n", p.nome);
        }
    }
    printf("\n");

    imprimirRequisicao(triagem);
    printf("\n");

    printf(">>> Removendo 3 pacientes para atendimento...\n");
    Paciente atendido;

    for (int i = 0; i < 3; i++) {
        if (removerPaciente(triagem, &atendido)) {
            printf("Atendendo: %s (ID %d) - Prioridade %d\n", atendido.nome, atendido.id, atendido.prioridade);
        } else {
            printf("A fila esta vazia!\n");
        }
    }
    printf("\n");
    printf(">>> Estado apos atendimentos:\n");
    imprimirRequisicao(triagem);
    printf("\n");

    printf(">>> Encerrando o sistema e liberando memoria...\n");
    destruirRequisicao(&triagem);

    if (triagem == NULL) {
        printf("Memoria liberada com sucesso. Ponteiro nulo.\n");
    }

    return 0;
}
