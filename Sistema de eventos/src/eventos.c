#include <stdio.h>
#include <string.h>
#include "eventos.h"

void criarEvento(Evento_t eventos[], int *qtd) {
    Evento_t *e = &eventos[*qtd];
    e->id = *qtd + 1;

    printf("Digite o nome do evento: ");
    getchar();
    fgets(e->nome, 100, stdin);
    e->nome[strcspn(e->nome, "\n")] = 0;

    printf("Digite a data do evento (DD/MM/AAAA): ");
    fgets(e->data, 20, stdin);
    e->data[strcspn(e->data, "\n")] = 0;

    printf("Digite a quantidade de vagas totais: ");
    scanf("%d", &e->vagasTotais);
    e->vagasOcupadas = 0;

    criarFila(&(e->filaEspera));

    printf("Evento criado com sucesso! ID gerado: %d\n", e->id);
    (*qtd)++;
}

void listarEventos(Evento_t eventos[], int qtd) {
    if (qtd == 0) {
        printf("Nenhum evento cadastrado.\n");
        return;
    }
    for (int i = 0; i < qtd; i++) {
        printf("ID: %d | Evento: %s | Data: %s | Vagas Disponiveis: %d/%d\n", 
               eventos[i].id, eventos[i].nome, eventos[i].data, 
               vagasDisponiveis(&eventos[i]), eventos[i].vagasTotais);
    }
}

int vagasDisponiveis(Evento_t *e) {
    return e->vagasTotais - e->vagasOcupadas;
}