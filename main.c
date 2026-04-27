#include <stdio.h>
#include "requisicao.h"
#include "estrutura.h"

#define LIMIAR_ALERTA 3

static void separador(const char *titulo) {
    printf("\n==============================================\n");
    printf("  %s\n", titulo);
    printf("==============================================\n");
}

int main(void) {
    Lista fila;
    lista_inicializar(&fila);

    printf("##############################################\n");
    printf("##  Motor de Triagem — SA1 pt.2             ##\n");
    printf("##  Lista Duplamente Encadeada              ##\n");
    printf("##############################################\n");

    separador("FASE 1 — Triagem normal (inserir_triagem)");

    Requisicao pacientes[] = {
        cria_requisicao("Ana Paula Ferreira",  1001, "CARD-01"),
        cria_requisicao("Bruno Souza Lima",    1002, "ORTO-03"),
        cria_requisicao("Carla Mendes Rocha",  1003, "NEUR-07"),
        cria_requisicao("Diego Alves Neto",    1004, "DERM-02"),
        cria_requisicao("Eliane Costa Pinto",  1005, "ONCO-11"),
    };

    int n = (int)(sizeof(pacientes) / sizeof(pacientes[0]));
    for (int i = 0; i < n; i++) {
        if (inserir_triagem(&fila, pacientes[i])) {
            printf("[TRIAGEM] %s | Inscricao: %d\n",
                   pacientes[i].nome_paciente,
                   pacientes[i].codigo_inscricao);
        }
    }

    printf("\nPacientes em espera: %d\n", lista_tamanho(&fila));
    if (lista_tamanho(&fila) > LIMIAR_ALERTA) {
        printf("[ALERTA] Acionar instituicao parceira!\n");
    }

    separador("FASE 2 — Auditoria bidirecional inicial");
    imprimir_auditoria(&fila);

    separador("FASE 3 — Emergencia (inserir_emergencia)");

    Requisicao emergencia1 = cria_requisicao("Fernando Ramos",   2001, "UTI-01");
    Requisicao emergencia2 = cria_requisicao("Gabriela Nunes",   2002, "UTI-02");

    inserir_emergencia(&fila, emergencia1);
    printf("[EMERGENCIA] %s inserido no topo.\n", emergencia1.nome_paciente);

    inserir_emergencia(&fila, emergencia2);
    printf("[EMERGENCIA] %s inserido no topo.\n", emergencia2.nome_paciente);

    printf("\nAuditoria apos emergencias:\n");
    imprimir_auditoria(&fila);

    separador("FASE 4 — Atendimento FIFO (atender_paciente)");

    for (int i = 0; i < 4; i++) {
        Requisicao atendido;
        if (atender_paciente(&fila, &atendido)) {
            printf("[ATENDIDO]\n");
            exibe_requisicao(&atendido);
            printf("  Fila restante: %d\n\n", lista_tamanho(&fila));
        }
    }

    separador("FASE 5 — Remocao por ID (remover_paciente_id)");

    printf("Removendo paciente ID 1003 (meio da lista)...\n");
    if (remover_paciente_id(&fila, 1003)) {
        printf("[OK] Paciente 1003 removido.\n");
    }

    printf("\nRemovendo paciente ID 1005 (cauda da lista)...\n");
    if (remover_paciente_id(&fila, 1005)) {
        printf("[OK] Paciente 1005 removido.\n");
    }

    printf("\nTentando remover ID inexistente (9999)...\n");
    remover_paciente_id(&fila, 9999);

    printf("\nAuditoria apos remocoes por ID:\n");
    imprimir_auditoria(&fila);

    separador("FASE 6 — Esvaziando a fila");

    while (!lista_esta_vazia(&fila)) {
        Requisicao atendido;
        atender_paciente(&fila, &atendido);
        printf("[ATENDIDO] %s (inscricao %d)\n",
               atendido.nome_paciente, atendido.codigo_inscricao);
    }

    separador("FASE 7 — Testes de borda");

    printf("Tentando atender com fila vazia:\n");
    atender_paciente(&fila, NULL);

    printf("\nAuditoria com fila vazia:\n");
    imprimir_auditoria(&fila);

    printf("\nInserindo e removendo um unico paciente:\n");
    Requisicao unico = cria_requisicao("Paciente Unico", 3001, "TEST-01");
    inserir_triagem(&fila, unico);
    imprimir_auditoria(&fila);
    Requisicao saiu;
    atender_paciente(&fila, &saiu);
    printf("[ATENDIDO] %s\n", saiu.nome_paciente);
    printf("Fila apos: %d paciente(s)\n", lista_tamanho(&fila));

    lista_destruir(&fila);

    printf("\n##############################################\n");
    printf("##  Memoria liberada. Sistema encerrado.   ##\n");
    printf("##############################################\n\n");

    return 0;
}
