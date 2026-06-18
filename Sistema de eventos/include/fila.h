#ifndef FILA_H
#define FILA_H

#include <stdbool.h>

typedef struct No {
    int idParticipante;
    struct No *prox;
} No;

typedef struct Fila {
    int tamanho;
    No *inicio;
    No *fim;
} Fila_t;

void criarFila(Fila_t *f);
bool estaVazia(Fila_t *f);
void enfileirar(Fila_t *f, int idParticipante);
int desenfileirar(Fila_t *f);
int frente(Fila_t *f);
int tamanhoFila(Fila_t *f);
void lista(Fila_t *f);

#endif