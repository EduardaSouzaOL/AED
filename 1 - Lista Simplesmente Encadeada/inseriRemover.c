#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *prox;
} Node;

void inserir_Node(Node **head, int n){
    Node *novo = (Node *)malloc(sizeof(Node));

    if(head == NULL){
        *head = novo;
    }

    if(novo != NULL){
        novo->valor = n;
        novo->prox = *head;
        *head = novo;
    }
}

void removerInicio(Node **head){
    
    if(*head != NULL){ 
        Node *temp = *head;
        *head = (*head)->prox;
        free(temp);
    }
}

void inserirFinal(Node **head, int valor){
    Node *novo_final = (Node*)malloc(sizeof(Node));
    Node *aux = *head;
    
    novo_final->valor = valor;
    novo_final->prox = NULL; 
    
    if(*head == NULL){
        *head = novo_final;
        return;
    }
    while (aux->prox != NULL) 
    {
        aux = aux->prox; 
    }
    aux->prox = novo_final; 
}

void removerFinal(Node** head, int valor_final){
    if(*head == NULL){ 
        return;
    }
    
    if(((*head)->prox) == NULL){
        Node *temp = *head;
        *head = NULL;
        free(temp);
        return;
    }
    
    Node *atual = *head;
    while(atual->prox->prox != NULL){
        atual = atual->prox;
    }
    
    Node *temp = atual->prox; 
    atual->prox = NULL; 
    free(temp);
}

void imprimirLista(Node *head) {
    Node *atual = head;
    printf("Lista atual: ");
    while (atual != NULL) {
        printf("%d -> ", atual->valor);
        atual = atual->prox;
    }
    printf("NULL\n\n");
}

void inserirPosicao(Node **head, int valor, int posicao) {
    Node *novo = (Node *)malloc(sizeof(Node));
    novo->valor = valor;
    novo->prox = NULL;

    if (posicao == 0) {
        novo->prox = *head;
        *head = novo;
        return;
    }

    Node *atual = *head;
    for (int i = 0; i < posicao - 1 && atual != NULL; i++) {
        atual = atual->prox;
    }

    if (atual == NULL) {
        printf("Posição inválida.\n");
        free(novo);
        return;
    }

    novo->prox = atual->prox;
    atual->prox = novo;
}

void removerPosicao(Node **head, int posicao) {
    if (*head == NULL) {
        return;
    }

    if (posicao == 0) {
        Node *temp = *head;
        *head = (*head)->prox;
        free(temp);
        return;
    }

    Node *atual = *head;
    for (int i = 0; i < posicao - 1 && atual->prox != NULL; i++) {
        atual = atual->prox;
    }

    if (atual->prox == NULL) {
        printf("Posição inválida.\n");
        return;
    }

    Node *temp = atual->prox;
    atual->prox = temp->prox;
    free(temp);
}

int main() {


    printf("1");

    return 0;
}