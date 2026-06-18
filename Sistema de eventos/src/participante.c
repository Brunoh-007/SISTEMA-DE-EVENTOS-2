#include <stdio.h>
#include <string.h>
#include "participante.h"

void cadastrarParticipante(Participante_t participante[], int *qtd) {
    Participante_t *p = &participante[*qtd];
    p->id = *qtd + 1;

    printf("Digite o nome do participante: ");
    getchar(); 
    fgets(p->nome, 50, stdin);
    p->nome[strcspn(p->nome, "\n")] = 0;

    printf("Digite o email: ");
    fgets(p->email, 50, stdin);
    p->email[strcspn(p->email, "\n")] = 0;

    printf("Digite a data de cadastro (DD/MM/AAAA): ");
    fgets(p->dataCadastro, 20, stdin);
    p->dataCadastro[strcspn(p->dataCadastro, "\n")] = 0;

    printf("Participante cadastrado com sucesso! ID gerado: %d\n", p->id);
    (*qtd)++;
}

void exibirDadosParticipante(Participante_t *p) {
    printf("ID: %d | Nome: %s | Email: %s | Cadastrado em: %s\n", p->id, p->nome, p->email, p->dataCadastro);
}