#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *prox;
} Node;

// Inserção na Pilha (Push) - Insere no início
void inserirPilha(Node **topo, int valor) {
    Node *novoNo = (Node *)malloc(sizeof(Node));
    if (novoNo == NULL) {
        printf("Erro: Falha na alocacao de memoria.\n");
        return;
    }
    novoNo->valor = valor;
    novoNo->prox = *topo;
    *topo = novoNo;
}

// Remoção na Pilha (Pop) - Remove do início
void removerPilha(Node **topo) {
    if (*topo == NULL) {
        printf("Erro: A pilha esta vazia.\n");
        return;
    }
    Node *temp = *topo;
    *topo = (*topo)->prox;
    free(temp);
}

// Impressão da Pilha
void imprimirPilha(Node *topo) {
    if (topo == NULL) {
        printf("Pilha vazia.\n");
        return;
    }
    Node *atual = topo;
    while (atual != NULL) {
        printf("%d ", atual->valor);
        atual = atual->prox;
    }
    printf("\n");
}

int main(){
    printf("1");

    return 0;
}