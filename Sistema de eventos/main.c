#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "participante.h"
#include "eventos.h"
#include "inscricao.h"
#include "menu.h"

#define MAX_P 100
#define MAX_E 20
#define MAX_I 500

// Funcoes de Persistencia de Banco de Dados (.dat)
void salvarBancoDados(Participante_t p[], int qP, Evento_t e[], int qE, inscricao_t ins[], int qI) {
    FILE *fP = fopen("database/participantes.dat", "wb");
    if (fP) {
        fwrite(&qP, sizeof(int), 1, fP);
        fwrite(p, sizeof(Participante_t), qP, fP);
        fclose(fP);
    }

    FILE *fI = fopen("database/inscricoes.dat", "wb");
    if (fI) {
        fwrite(&qI, sizeof(int), 1, fI);
        fwrite(ins, sizeof(inscricao_t), qI, fI);
        fclose(fI);
    }

    FILE *fE = fopen("database/eventos.dat", "wb");
    if (fE) {
        fwrite(&qE, sizeof(int), 1, fE);
        for (int i = 0; i < qE; i++) {
            fwrite(&e[i].id, sizeof(int), 1, fE);
            fwrite(e[i].nome, sizeof(char), 100, fE);
            fwrite(e[i].data, sizeof(char), 20, fE);
            fwrite(&e[i].vagasTotais, sizeof(int), 1, fE);
            fwrite(&e[i].vagasOcupadas, sizeof(int), 1, fE);
            
            // Salva o tamanho da Fila e seus elementos em ordem
            int tamFila = e[i].filaEspera.tamanho;
            fwrite(&tamFila, sizeof(int), 1, fE);
            No* atual = e[i].filaEspera.inicio;
            while (atual != NULL) {
                fwrite(&atual->idParticipante, sizeof(int), 1, fE);
                atual = atual->prox;
            }
        }
        fclose(fE);
    }
}

void carregarBancoDados(Participante_t p[], int *qP, Evento_t e[], int *qE, inscricao_t ins[], int *qI) {
    FILE *fP = fopen("database/participantes.dat", "rb");
    if (fP) {
        fread(qP, sizeof(int), 1, fP);
        fread(p, sizeof(Participante_t), *qP, fP);
        fclose(fP);
    }

    FILE *fI = fopen("database/inscricoes.dat", "rb");
    if (fI) {
        fread(qI, sizeof(int), 1, fI);
        fread(ins, sizeof(inscricao_t), *qI, fI);
        fclose(fI);
    }

    FILE *fE = fopen("database/eventos.dat", "rb");
    if (fE) {
        fread(qE, sizeof(int), 1, fE);
        for (int i = 0; i < *qE; i++) {
            fread(&e[i].id, sizeof(int), 1, fE);
            fread(e[i].nome, sizeof(char), 100, fE);
            fread(e[i].data, sizeof(char), 20, fE);
            fread(&e[i].vagasTotais, sizeof(int), 1, fE);
            fread(&e[i].vagasOcupadas, sizeof(int), 1, fE);
            
            criarFila(&e[i].filaEspera);
            int tamFila = 0;
            fread(&tamFila, sizeof(int), 1, fE);
            for (int j = 0; j < tamFila; j++) { 
                int idPart;
                fread(&idPart, sizeof(int), 1, fE);
                enfileirar(&e[i].filaEspera, idPart);
            }
        }
        fclose(fE);
    }
}

int main() {
    Participante_t participantes[MAX_P];
    Evento_t eventos[MAX_E];
    inscricao_t inscricoes[MAX_I];

    int qtdParticipantes = 0, qtdEventos = 0, qtdInscricoes = 0;

    // Inicializa carregando dados anteriores, se existirem
    carregarBancoDados(participantes, &qtdParticipantes, eventos, &qtdEventos, inscricoes, &qtdInscricoes);

    int opcao, idPart, idEv;

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida.\n");
            getchar();
            continue;
        }

        switch (opcao) {
            case 1:
                if (qtdParticipantes < MAX_P) {
                    cadastrarParticipante(participantes, &qtdParticipantes);
                } else printf("Banco de participantes cheio.\n");
                break;

            case 2:
                if (qtdEventos < MAX_E) {
                    criarEvento(eventos, &qtdEventos);
                } else printf("Banco de eventos cheio.\n");
                break;

            case 3:
                printf("\n--- EVENTOS CADASTRADOS ---\n");
                listarEventos(eventos, qtdEventos);
                break;

            case 4:
                printf("\n--- NOVA INSCRICAO ---\n");
                printf("Digite o ID do Participante: ");
                scanf("%d", &idPart);
                printf("Digite o ID do Evento: ");
                scanf("%d", &idEv);

                if (idEv <= 0 || idEv > qtdEventos || idPart <= 0 || idPart > qtdParticipantes) {
                    printf("Erro: Participante ou Evento nao existe.\n");
                    break;
                }

                Evento_t *eSel = &eventos[idEv - 1];
                inscricao_t *novaInsc = &inscricoes[qtdInscricoes];
                novaInsc->id = qtdInscricoes + 1;
                novaInsc->idParticipante = idPart;
                novaInsc->idEvento = idEv;
                printf("Digite a data de hoje (DD/MM/AAAA): ");
                getchar();
                fgets(novaInsc->dataInscricao, 20, stdin);
                novaInsc->dataInscricao[strcspn(novaInsc->dataInscricao, "\n")] = 0;

                // Regra do Fluxo Principal do seu Diagrama
                if (eSel->vagasOcupadas < eSel->vagasTotais) {
                    eSel->vagasOcupadas++;
                    novaInsc->status = CONFIRMADA;
                    printf("Vagas disponiveis! Inscricao criada com status CONFIRMADA.\n");
                } else {
                    novaInsc->status = FILA_ESPERA;
                    enfileirar(&(eSel->filaEspera), idPart);
                    printf("Vagas esgotadas! Participante adicionado à Fila de Espera do Evento.\n");
                }
                qtdInscricoes++;
                break;

            case 5:
                printf("\n--- CANCELAR INSCRICAO ---\n");
                printf("Digite o ID do Evento: ");
                scanf("%d", &idEv);
                printf("Digite o ID do Participante que deseja cancelar: ");
                scanf("%d", &idPart);

                if (idEv <= 0 || idEv > qtdEventos) {
                    printf("Evento invalido.\n");
                    break;
                }

                Evento_t *eCanc = &eventos[idEv - 1];
                bool achou = false;

                for (int i = 0; i < qtdInscricoes; i++) {
                    if (inscricoes[i].idEvento == idEv && inscricoes[i].idParticipante == idPart && inscricoes[i].status == CONFIRMADA) {
                        inscricoes[i].status = CANCELADA;
                        eCanc->vagasOcupadas--;
                        achou = true;
                        printf("Inscricao CONFIRMADA cancelada com sucesso.\n");
                        break;
                    }
                }

                if (!achou) {
                    printf("Nenhuma inscricao CONFIRMADA ativa encontrada para esses IDs.\n");
                    break;
                }

                // Regra de Cancelamento do seu Diagrama: Promover proximo da Fila
                if (!estaVazia(&(eCanc->filaEspera))) {
                    int proximoId = desenfileirar(&(eCanc->filaEspera));
                    
                    for (int i = 0; i < qtdInscricoes; i++) {
                        if (inscricoes[i].idEvento == idEv && inscricoes[i].idParticipante == proximoId && inscricoes[i].status == FILA_ESPERA) {
                            inscricoes[i].status = CONFIRMADA;
                            eCanc->vagasOcupadas++;
                            printf("Sucesso: Participante ID %d foi promovido da Fila para Inscricao CONFIRMADA!\n", proximoId);
                            break;
                        }
                    }
                }
                break;

            case 6:
                printf("Digite o ID do Evento: ");
                scanf("%d", &idEv);
                if (idEv > 0 && idEv <= qtdEventos) {
                    printf("\n--- FILA DE ESPERA DEL EVENTO: %s ---\n", eventos[idEv - 1].nome);
                    lista(&(eventos[idEv - 1].filaEspera));
                } else printf("Evento inexistente.\n");
                break;

            case 0:
                printf("Salvando dados na pasta database... Ate mais!\n");
                salvarBancoDados(participantes, qtdParticipantes, eventos, qtdEventos, inscricoes, qtdInscricoes);
                break;

            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    // Desaloca filas da memoria antes de fechar o programa totalmente
    for (int i = 0; i < qtdEventos; i++) {
        while (!estaVazia(&(eventos[i].filaEspera))) {
            desenfileirar(&(eventos[i].filaEspera));
        }
    }

    return 0;
}