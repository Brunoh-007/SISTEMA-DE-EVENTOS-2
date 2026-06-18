#ifndef INSCRICAO_H
#define INSCRICAO_H

#include <stdbool.h>

typedef enum {
    CONFIRMADA = 1,
    FILA_ESPERA = 2,
    CANCELADA = 3
} StatusInscricao;

typedef struct {
    int id;
    int idParticipante;
    int idEvento;
    char dataInscricao[20];
    StatusInscricao status;
} inscricao_t;

#endif