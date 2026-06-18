#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

void criarFila(Fila_t *f) {
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

bool estaVazia(Fila_t *f) {
    return f->tamanho == 0;
}

void enfileirar(Fila_t *f, int idParticipante) {
    No* novoNo = (No*) malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("Erro: Memoria cheia!\n");
        return;
    }
    novoNo->idParticipante = idParticipante;
    novoNo->prox = NULL;

    if (estaVazia(f)) {
        f->inicio = novoNo;
    } else {
        f->fim->prox = novoNo;
    }
    f->fim = novoNo;
    f->tamanho++;
}

int desenfileirar(Fila_t *f) {
    if (estaVazia(f)) return -1;

    No* temp = f->inicio;
    int id = temp->idParticipante;
    
    f->inicio = f->inicio->prox;
    if (f->inicio == NULL) {
        f->fim = NULL;
    }
    
    free(temp);
    f->tamanho--;
    return id;
}

int frente(Fila_t *f) {
    if (estaVazia(f)) return -1;
    return f->inicio->idParticipante;
}

int tamanhoFila(Fila_t *f) {
    return f->tamanho;
}

void lista(Fila_t *f) {
    if (estaVazia(f)) {
        printf("Nenhum participante na fila de espera.\n");
        return;
    }
    No* atual = f->inicio;
    int pos = 1;
    while (atual != NULL) {
        printf("  %dº Lugar - ID Participante: %d\n", pos++, atual->idParticipante);
        atual = atual->prox;
    }
}