#ifndef EVENTOS_H
#define EVENTOS_H

#include "fila.h"

typedef struct {
    int id;
    char nome[100];
    char data[20];
    int vagasTotais;
    int vagasOcupadas;
    Fila_t filaEspera; 
} Evento_t;

void criarEvento(Evento_t eventos[], int *qtd);
void listarEventos(Evento_t eventos[], int qtd);
int vagasDisponiveis(Evento_t *e);

#endif
