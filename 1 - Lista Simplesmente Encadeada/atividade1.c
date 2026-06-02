#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int valor;
    struct Node *prox;
}Node;

int valorNaLista(Node *head, int valor_procurado){
    while(head != NULL){
        if(head->valor == valor_procurado){
            return 1;
        }else{
            head = head->prox;
        }   
    } return 0;
}

int main(){
    struct Node *head;


    return 0;
}