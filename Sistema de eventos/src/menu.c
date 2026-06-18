#include <stdio.h>
#include "menu.h"

void exibirMenu() {
    printf("\n=============================================\n");
    printf("         SISTEMA DE GESTAO DE EVENTOS        \n");
    printf("=============================================\n");
    printf("1. Cadastrar Participante\n");
    printf("2. Criar Novo Evento\n");
    printf("3. Listar Eventos Disponiveis\n");
    printf("4. Inscrever Participante em Evento (Fluxo Principal)\n");
    printf("5. Cancelar Inscricao (Promove automatico da Fila)\n");
    printf("6. Ver Fila de Espera de um Evento\n");
    printf("0. Sair e Salvar Dados\n");
    printf("=============================================\n");
    printf("Escolha uma opcao: ");
}