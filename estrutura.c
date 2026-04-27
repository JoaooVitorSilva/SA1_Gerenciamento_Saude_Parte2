#include <stdio.h>
#include <stdlib.h>
#include "estrutura.h"

static No* criar_no(Requisicao req) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "[ERRO] criar_no: falha ao alocar memoria.\n");
        return NULL;
    }
    novo->dados    = req;
    novo->previous = NULL;
    novo->next     = NULL;
    return novo;
}

void lista_inicializar(Lista *lista) {
    lista->head = NULL;
    lista->tail = NULL;
    lista->size = 0;
}

void lista_destruir(Lista *lista) {
    No *atual = lista->head;
    while (atual != NULL) {
        No *proximo = atual->next;
        free(atual);
        atual = proximo;
    }
    lista->head = NULL;
    lista->tail = NULL;
    lista->size = 0;
}

int lista_esta_vazia(const Lista *lista) {
    return lista->size == 0;
}

int lista_tamanho(const Lista *lista) {
    return lista->size;
}

int inserir_emergencia(Lista *lista, Requisicao req) {
    No *novo = criar_no(req);
    if (novo == NULL) return 0;

    if (lista->head == NULL) {
        lista->head = novo;
        lista->tail = novo;
    } else {
        novo->next          = lista->head;
        lista->head->previous = novo;
        lista->head         = novo;
    }

    lista->size++;
    return 1;
}

int inserir_triagem(Lista *lista, Requisicao req) {
    No *novo = criar_no(req);
    if (novo == NULL) return 0;

    if (lista->tail == NULL) {
        lista->head = novo;
        lista->tail = novo;
    } else {
        novo->previous    = lista->tail;
        lista->tail->next = novo;
        lista->tail       = novo;
    }

    lista->size++;
    return 1;
}

int atender_paciente(Lista *lista, Requisicao *destino) {
    if (lista->head == NULL) {
        fprintf(stderr, "[AVISO] atender_paciente: fila vazia.\n");
        return 0;
    }

    No *removido = lista->head;

    if (destino != NULL) {
        *destino = removido->dados;
    }

    lista->head = removido->next;

    if (lista->head != NULL) {
        lista->head->previous = NULL;
    } else {
        lista->tail = NULL;
    }

    free(removido);
    lista->size--;
    return 1;
}

int remover_paciente_id(Lista *lista, int id) {
    No *atual = lista->head;

    while (atual != NULL) {
        if (atual->dados.codigo_inscricao == id) {

            if (atual->previous != NULL) {
                atual->previous->next = atual->next;
            } else {
                lista->head = atual->next;
            }

            if (atual->next != NULL) {
                atual->next->previous = atual->previous;
            } else {
                lista->tail = atual->previous;
            }

            free(atual);
            lista->size--;
            return 1;
        }
        atual = atual->next;
    }

    fprintf(stderr, "[AVISO] remover_paciente_id: inscricao %d nao encontrada.\n", id);
    return 0;
}

void imprimir_auditoria(const Lista *lista) {
    printf("  >> Cabeca para Cauda:\n");
    No *atual = lista->head;
    if (atual == NULL) {
        printf("     (fila vazia)\n");
    }
    while (atual != NULL) {
        printf("     [%d] %s (%s)\n",
               atual->dados.codigo_inscricao,
               atual->dados.nome_paciente,
               atual->dados.codigo_procedimento);
        atual = atual->next;
    }

    printf("  >> Cauda para Cabeca:\n");
    atual = lista->tail;
    if (atual == NULL) {
        printf("     (fila vazia)\n");
    }
    while (atual != NULL) {
        printf("     [%d] %s (%s)\n",
               atual->dados.codigo_inscricao,
               atual->dados.nome_paciente,
               atual->dados.codigo_procedimento);
        atual = atual->previous;
    }
}
