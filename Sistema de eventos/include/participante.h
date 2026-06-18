#ifndef PARTICIPANTE_H
#define PARTICIPANTE_H

typedef struct {
   int id;
   char nome[50];
   char email[50];
   char dataCadastro[20];
} Participante_t;

void cadastrarParticipante(Participante_t participante[], int *qtd);
void exibirDadosParticipante(Participante_t *p);

#endif
