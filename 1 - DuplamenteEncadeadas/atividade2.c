#include <stdio.h>
/*
2. Implemente as seguintes funções para uma lista duplamente encadeada:

*/
typedef struct Node
{
    int valor;
    struct Node *prox;
    struct Node *ant;
}Node;

typedef struct Lista{
    Node *head;
    Node *tail;
}Lista;

void InserOrd(Lista *lista, int valor){
    Node *novo = (Node*)malloc(sizeof(Node));
    if(lista->head == NULL){
        
    }
}