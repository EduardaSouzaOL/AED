#include <stdio.h>
typedef struct Node{
      int valor;
      struct Node *prox;
}Node;

void inserir(Node **head, Node **tail, int valor);
void imprimir(Node *head, Node *tail);
int tamanho(Node *head,  Node *tail);
void removerPrimeiro(Node **head, Node **tail);

int main(void) {   
  Node *head = NULL;
  Node *tail = NULL;
  imprimir(head, tail);

 // printf("\nTamanho: %d", tamanho(head));
  //inserção de nós
  inserirPrimeiro(&head, &tail, 40);
  inserirPrimeiro(&head, &tail, 96);
  inserirPrimeiro(&head, &tail, 53);

  //impressão da lista
  imprimir(head, tail);

  //tamanho da lista
  printf("\n\nTamanho: %d \n\n", tamanho(head, tail));

  //remocao de um nó
  removerPrimeiro(&head,&tail);

  imprimir(head, tail);
  return 0;
}

//insere um novo nó na lista
void inserirPrimeiro(Node **head, Node **tail, int valor) {
  Node *novo = (Node *) malloc(sizeof(Node));
  if(novo != NULL){
    novo->valor = valor;    
    if(*head==NULL){
      *head = *tail = novo;
    }else{
      novo->prox = *head;
      *head = novo;
    }
    (*tail)->prox = *head;
  }
}

//imprime toda a lista
void imprimir(Node *head, Node *tail) { 
  if(head != NULL){  
    do{
      printf("%d -> ",head->valor);
      head = head->prox;
    }while(head != tail->prox);
  }
  printf("NULL\n");
}

//retorna o tamanho da lista
int tamanho(Node *head, Node *tail) {
  int contador = 0;
  if(head != NULL){
    do{
      head = head->prox;
      contador ++;
    }while(head != tail->prox);
  }
  return(contador);
}

//Remove o elemento na primeira posição
void removerPrimeiro(Node **head, Node **tail) {
  if(*head != NULL){
    Node *aux = *head;
    if(*head == *tail){
      *head = *tail = NULL;
    }else{  
      *head = (*head)->prox;
      (*tail)->prox = *head;
    }
    free(aux);
  }
}
// forms
void inserirFinal(Node **head, Node **tail, int valor) {
  Node *novo = (Node *) malloc(sizeof(Node));
  if(novo != NULL){
    novo->valor = valor;    
    if(*head==NULL){
      *head = *tail = novo;
    }else{
      (*tail)->prox = novo;
      *tail = novo;
    }
    (*tail)->prox = *head;
  }
}

void removerFinal(Node **head, Node **tail) {
  if(*head != NULL){
    Node *aux = *head;
    if(*head == *tail){
      *head = *tail = NULL;
    }else{  
      while(aux->prox != *tail){
        aux = aux->prox;
      }
      aux->prox = *head;
      free(*tail);
      *tail = aux;
    }
  }
}
