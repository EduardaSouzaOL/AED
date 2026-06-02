#include <stdio.h>
#include <stdlib.h>

// Estrutura do Nó
typedef struct Node {
    int valor;
    struct Node* prox;
} Node;


// Função auxiliar para alocar e inicializar um novo nó
Node* criarNode(int valor) {
    Node* novo = (Node*)malloc(sizeof(Node));
    if (!novo) {
        printf("Erro de alocação de memória!\n");
        exit(1);
    }
    novo->valor = valor;
    novo->prox = NULL;
    return novo;
}

// Inserção no Início
void inserirInicio(Node** head, int valor) {
    Node* novo = criarNode(valor);
    
    if (*head == NULL) {
        novo->prox = novo; // Aponta para si mesmo criando o ciclo
        *head = novo;
    } else {
        Node* temp = *head;
        // Encontra o último nó para atualizar seu ponteiro
        while (temp->prox != *head) {
            temp = temp->prox;
        }
        novo->prox = *head; // Novo nó aponta para a antiga cabeça
        temp->prox = novo;    // Último nó aponta para o novo nó
        *head = novo;          // Atualiza a cabeça da lista
    }
}

// Inserção no Final
void inserirFinal(Node** head, int valor) {
    Node* novo = criarNode(valor);
    
    if (*head == NULL) {
        novo->prox = novo;
        *head = novo;
    } else {
        Node* temp = *head;
        // Percorre até o último nó
        while (temp->prox != *head) {
            temp = temp->prox;
        }
        temp->prox = novo;    // Antigo último nó aponta para o novo
        novo->prox = *head; // Novo último nó aponta para a cabeça
    }
}

// Inserção no Meio (Após um valor específico)
void inserirMeio(Node** head, int valorBusca, int valor) {
    if (*head == NULL) {
        printf("Lista vazia.\n");
        return;
    }
    
    Node* temp = *head;
    do {
        if (temp->valor == valorBusca) {
            Node* novo = criarNode(valor);
            novo->prox = temp->prox; // Novo nó aponta para o próximo do temp
            temp->prox = novo;          // Temp aponta para o novo nó
            return;
        }
        temp = temp->prox;
    } while (temp != *head);
    
    printf("Valor %d não encontrado na lista.\n", valorBusca);
}

// Inserção no Início
void inserirInicio(Node** head, int valor) {
    Node* novo = criarNode(valor);
    
    if (*head == NULL) {
        novo->prox = novo; // Aponta para si mesmo criando o ciclo
        *head = novo;
    } else {
        Node* temp = *head;
        // Encontra o último nó para atualizar seu ponteiro
        while (temp->prox != *head) {
            temp = temp->prox;
        }
        novo->prox = *head; // Novo nó aponta para a antiga cabeça
        temp->prox = novo;    // Último nó aponta para o novo nó
        *head = novo;          // Atualiza a cabeça da lista
    }
}

// Inserção no Final
void inserirFinal(Node** head, int valor) {
    Node* novo = criarNode(valor);
    
    if (*head == NULL) {
        novo->prox = novo;
        *head = novo;
    } else {
        Node* temp = *head;
        // Percorre até o último nó
        while (temp->prox != *head) {
            temp = temp->prox;
        }
        temp->prox = novo;    // Antigo último nó aponta para o novo
        novo->prox = *head; // Novo último nó aponta para a cabeça
    }
}

// Inserção no Meio (Após um valor específico)
void inserirMeio(Node** head, int valorBusca, int valor) {
    if (*head == NULL) {
        printf("Lista vazia.\n");
        return;
    }
    
    Node* temp = *head;
    do {
        if (temp->valor == valorBusca) {
            Node* novo = criarNode(valor);
            novo->prox = temp->prox; // Novo nó aponta para o próximo do temp
            temp->prox = novo;          // Temp aponta para o novo nó
            return;
        }
        temp = temp->prox;
    } while (temp != *head);
    
    printf("Valor %d não encontrado na lista.\n", valorBusca);
}

// Remoção no Início
void removerInicio(Node** head) {
    if (*head == NULL) return; // Lista vazia

    Node* temp = *head;
    
    // Se houver apenas um nó na lista
    if (temp->prox == *head) {
        free(*head);
        *head = NULL;
    } else {
        Node* ultimo = *head;
        // Encontra o último nó
        while (ultimo->prox != *head) {
            ultimo = ultimo->prox;
        }
        *head = temp->prox;   // Atualiza a cabeça para o segundo nó
        ultimo->prox = *head; // Último nó aponta para a nova cabeça
        free(temp);                // Libera a antiga cabeça
    }
}

// Remoção no Final
void removerFinal(Node** head) {
    if (*head == NULL) return;

    Node* temp = *head;
    Node* anterior = NULL;

    // Se houver apenas um nó
    if (temp->prox == *head) {
        free(*head);
        *head = NULL;
    } else {
        // Percorre até o último nó, guardando o penúltimo
        while (temp->prox != *head) {
            anterior = temp;
            temp = temp->prox;
        }
        anterior->prox = *head; // Penúltimo se torna o último e aponta para a cabeça
        free(temp);                  // Libera o último
    }
}

// Remoção no Meio (Remove um valor específico)
void removerMeio(Node** head, int valor) {
    if (*head == NULL) return;

    Node* atual = *head;
    Node* anterior = NULL;

    // Se o valor a ser removido estiver na cabeça
    if (atual->valor == valor) {
        removerInicio(head);
        return;
    }

    // Procura o valor no resto da lista
    do {
        anterior = atual;
        atual = atual->prox;
        if (atual->valor == valor) {
            anterior->prox = atual->prox; // Pula o nó atual
            free(atual); // Libera o nó
            return;
        }
    } while (atual->prox != *head); // O `prox` é verificado para evitar avaliar a cabeça novamente

    printf("Valor %d não encontrado para remoção.\n", valor);
}