#include <stdio.h>
#include <stdlib.h>
/*
2. Implemente as seguintes funções para uma lista duplamente encadeada:
a) Inserir Final SEM TAIL
b) Remover Final SEM TAIL
c) Inserir Final COM TAIL
d) Remover Final COM TAIL
*/
typedef struct Node
{
    int valor;
    struct Node *prox;
    struct Node *ant;
} Node;

typedef struct Lista{
    Node *head;
    Node *tail;
} Lista;

// SEM TAIL
void InserirFinal(Node **head, int v)
{
    Node *novo = (Node *)malloc(sizeof(Node));
    if (novo != NULL)
    {
        novo->valor = v;
        novo->prox = NULL;
        if (*head == NULL)
        {
            novo->ant = NULL;
            *head = novo;
        }
        else
        {
            Node *aux = *head;
            while (aux->prox != NULL)
                aux = aux->prox;

            aux->prox = novo;
            novo->ant = aux;
        }
    }
}

// SEM TAIL
void RemoverUltimo(Node **head)
{
    if (head != NULL)
        //return;

    if ((*head)->prox == NULL)
    {
        free(*head);
        *head = NULL;
        //return;
    }
    Node *aux = *head;
    while (aux->prox->prox != NULL)
    {
        aux = aux->prox;
    }
    free(aux->prox);
    aux->prox = NULL;
}



void InserirFinalComTail(Lista *lista, int v)
{
    Node *novo_final = (Node *)malloc(sizeof(Node));
    if (novo_final != NULL)
    {
        novo_final->valor = v;
        if (lista->head == NULL)
        {
            novo_final->ant = NULL;
            lista->head = novo_final;
            lista->tail = novo_final;
        }
        else
        {
            lista->tail->prox = novo_final;
            novo_final->ant = lista->tail;
            lista->tail = novo_final;
        }
    }
}

void RemoverUltimoComTail(Lista *lista)
{
    if (lista->head == NULL)
        return;

    if (lista->head->prox == NULL)
    {
        free(lista->head);
        lista->head = NULL;
        lista->tail = NULL;
        return;
    }
    Node *aux = lista->tail;
    lista->tail = aux->ant;
    lista->tail->prox = NULL;
    free(aux);
}