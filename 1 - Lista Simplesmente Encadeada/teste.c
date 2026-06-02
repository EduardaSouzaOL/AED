#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *prox;
} Node;

void inserir_Node(Node **head, int n){
    Node *novo = (Node *)malloc(sizeof(Node));

    if(novo != NULL){
        novo->valor = n;
        novo-> prox = *head;
        *head = novo;

    }
}

void imprimirLista(Node *head){
    while(head != NULL){
        printf("O valor do No atual %d", head->valor);
        head = head->prox;
    }
    printf("NULL\n");
}

int TamanhoLista(Node *head){
    int contador;
    while(head != NULL){
        head = head->prox;
        contador ++;
        
    }
    return contador;
}

int valorNaLista(Node *head, int valor_procurado){
    while(head != NULL){
        if(head->valor == valor_procurado){
            return 1;
        }else{
            head = head->prox;
        }   
    } return 0;
}

// remover inicio
void removerInicio(Node ** head){
    int valor = 0;

    if(*head == NULL){
        valor = (*head)->valor;
        Node *temp = *head;
        *head = (*head)->prox;
        free(temp);
    }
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

// prestar atenção nessa função
// o ** é necessário para modificar o valor da head, ou seja, o endereço do primeiro nó da lista
void inserirFinal(Node **head, int valor){
    Node *novo_final = (Node*)malloc(sizeof(Node));
    Node *aux = *head;
    // pos malloc adiciona o valor e o proximo do novo nó
    novo_final->valor = valor;
    novo_final->prox = NULL;
    // abre a head para ver o valor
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

void inserirPosicao(Node **head, int posicao){
    int i = 0;

    for(int i; i < posicao; i++){
        
    }
}

void removerFinal(Node **head, int posicao){
    if(*head == NULL){
        return;
    }
    for(int i = 0; i < posicao; i++){

    }
}

int main() {
    Node *head = NULL;
    int n = 10;
    inserir_Node(&head,n);

    imprimirLista(head);
    TamanhoLista(head);
    int tamanho = TamanhoLista(head);
    printf("%d", tamanho);

    printf("1");
    
    return 0;
}