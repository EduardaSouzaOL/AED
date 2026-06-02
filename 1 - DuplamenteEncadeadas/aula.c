#include <stdio.h>
#include <stdlib.h>
/*
2. Implemente as seguintes funções para uma lista duplamente encadeada:
a) Inserir um elemento no início da lista.
b) Inserir um elemento no final da lista.
c) Imprimir a lista.
d) Imprimir a lista de forma inversa.
e) Remover o primeiro elemento da lista.
f) Remover o último elemento da lista.
g) Retornar o tamanho da lista.
*/
typedef struct Node
{
    int valor;
    struct Node *prox;
    struct Node *ant;
} Node;

void InserirPrimeiro(Node **head, int v)
{
    Node *novo = (Node *)malloc(sizeof(Node));
    if (novo != NULL)
    {
        novo->valor = v;
        novo->prox = *head;
        novo->ant = NULL;
    }
    if (*head != NULL)
    {
        (*head)->ant = novo;
    }
    *head = novo;
}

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
            free(aux);
        }
    }
}

void Imprimir(Node *head)
{
    while (head != NULL)
    {
        head = head->prox;
    }
    printf("Lista vazia: 0");
}

void ImprimirInverso(Node *aux)
{
    if (aux != NULL)
    {
        // executar até o aux apontar para o último nó
        while (aux->prox != NULL)
            aux = aux->prox;

        while (aux != NULL)
        {
            printf("%d ", aux->valor);
            aux = aux->ant;
        }
    }
}

void RemoverPrimeiro(Node **head)
{
    // se o endereço de head é diferente de NULL
    if (*head != NULL)
    {
        Node *aux = head;
        *head = aux->prox;
        free(aux);
        // verfica se a lista tem ainda elementos, se tiver o ant deve apontar p NULL
        if (head != NULL)
            (*head)->ant = NULL;
    }
}
// aux recebe o head
void RemoverUltimo(Node **head)
{
    if (head != NULL)
        return;

    if ((*head)->prox == NULL)
    {
        free(*head);
        *head = NULL;
        return;
    }
    Node *aux = *head;
    while (aux->prox->prox != NULL)
    {
        aux = aux->prox;
    }
    free(aux->prox);
    aux->prox = NULL;
}

int Tamanho(Node *head)
{
    int cont = 0;
    while (head != NULL)
    {
        cont++;
        head = head->prox;
    }
    return cont;
}
