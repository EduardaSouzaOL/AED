#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node* prox;
} Node;

void push(Node **topo, int v) {
    Node *novo = (Node*)malloc(sizeof(Node));

    if(novo != NULL) {
        novo->valor = v;
        novo->prox = *topo;
        *topo = novo;
    } else {
        printf("Erro na alocação de memória.\n");
    }
}

void imprimirBase(Node *topo) {
    if (topo == NULL) {
        printf("A pilha esta vazia.\n");
        return;
    }
    
    Node *atual = topo;
    while (atual->prox != NULL) {
        atual = atual->prox;
    }
    printf("O valor da Base = %d\n", atual->valor);
}

void imprimirTopo(Node *topo) {
    if (topo != NULL) {
        printf("O topo da pilha = %d\n", topo->valor);
    } else {
        printf("A pilha esta vazia.\n");
    }
}

void removerTopo(Node **topo) {
    if (*topo != NULL) {
        Node *aux = *topo;
        *topo = (*topo)->prox;
        free(aux);
        printf("Elemento removido.\n");
    } else {
        printf("A pilha esta vazia, nao ha o que remover.\n");
    }
}

void ImprimirPar(Node *topo) {
    Node *atual = topo;
    int posicao = 1;
    
    printf("Nos em posicoes pares:\n");
    while (atual != NULL) {
        if (posicao % 2 == 0) {
            printf(" -> Valor do no = %d no indice %d\n", atual->valor, posicao);
        }
        atual = atual->prox;
        posicao++;
    }
}

int main() {
    Node *pilha = NULL;

    push(&pilha, 10);
    push(&pilha, 20);
    push(&pilha, 30);
    push(&pilha, 40);

    imprimirTopo(pilha);
    imprimirBase(pilha);
    ImprimirPar(pilha);

    removerTopo(&pilha);
    imprimirTopo(pilha);

    return 0;
}