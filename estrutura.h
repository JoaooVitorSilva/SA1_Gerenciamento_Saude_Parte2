#ifndef ESTRUTURA_H
#define ESTRUTURA_H

#include "requisicao.h"

typedef struct No {
    Requisicao  dados;
    struct No  *previous;
    struct No  *next;
} No;

typedef struct {
    No  *head;
    No  *tail;
    int  size;
} Lista;

void lista_inicializar(Lista *lista);
void lista_destruir(Lista *lista);

int lista_esta_vazia(const Lista *lista);
int lista_tamanho(const Lista *lista);

int inserir_emergencia(Lista *lista, Requisicao req);
int inserir_triagem(Lista *lista, Requisicao req);
int atender_paciente(Lista *lista, Requisicao *destino);
int remover_paciente_id(Lista *lista, int id);

void imprimir_auditoria(const Lista *lista);

#endif
