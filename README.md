# SA1 pt.2 — Motor de Triagem com Lista Duplamente Encadeada

Refatoração do sistema de gerenciamento de requisições de saúde da SA1, substituindo a Fila Simples por uma Lista Duplamente Encadeada.

## Estrutura do projeto

```
SA1_pt2/
├── requisicao.h / requisicao.c   # TAD Requisicao (herdado da SA1)
├── estrutura.h  / estrutura.c    # TAD Lista Duplamente Encadeada
└── main.c                        # Cenários de teste
```

## Como compilar e executar

```bash
gcc -Wall -Wextra -o triagem main.c requisicao.c estrutura.c
./triagem
```

## Evoluções em relação à SA1

| SA1 (Fila Simples) | SA1 pt.2 (Lista Dupla) |
|---|---|
| Nó com apenas `*proximo` | Nó com `*previous` e `*next` |
| Inserção somente no fim | Inserção no início O(1) e no fim O(1) |
| Remoção somente do topo | Remoção do topo, por ID em qualquer posição |
| Sem navegação reversa | Auditoria bidirecional (head→tail e tail→head) |

## Funções implementadas

- `inserir_emergencia()` — insere no topo (head) em O(1)
- `inserir_triagem()` — insere no fim (tail) em O(1)
- `atender_paciente()` — remove do topo (head)
- `remover_paciente_id(int id)` — localiza e remove de qualquer posição com a "Dança dos 4 Ponteiros"
- `imprimir_auditoria()` — imprime head→tail e tail→head, provando a navegação bidirecional

## Requisitos

- GCC

Em sistemas Debian/Ubuntu:

```bash
sudo apt install gcc
```
