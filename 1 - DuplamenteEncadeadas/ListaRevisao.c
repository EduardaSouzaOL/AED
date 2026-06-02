#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int valor;
    struct Node *prox;
    struct Node *ant;
} Node;

void InserirComeco(Node **head, int valor)
{
    Node *novo = (Node *)malloc(sizeof(Node)); // malloca
    if (novo != NULL)
    {                        // verifica se deu certo
        novo->valor = valor; // preenche o valor do novo
        novo->prox = *head;  //  o proximo vai ser o head antigo
        novo->ant = NULL;    // o anterior vai ser NULL

        if (*head != NULL)
        {                        // se o ponteiro head for diferente de NULL
            (*head)->ant = novo; // o head antigo, o seu ponteiro vai ser o novo;
        }

        *head = novo; // se não o ponteiro de head vai apontar para o novo;
    }
}

void InserirFinal(Node **head, int valor)
{
    Node *novo = (Node *)malloc(sizeof(Node));

    if (novo != NULL)
    {
        novo->valor = valor;
        novo->prox = NULL;
        if (*head == NULL)
        {
            novo->ant = NULL;
            *head = novo;
            return;
        }
        Node *temp = *head;
        while (temp->prox != NULL)
        {
            temp = temp->prox;
        }
        temp->prox = novo;
        novo->ant = temp;
    }
}

void InserirMeio(Node **head, int valor, int valorRef)
{
    Node *temp = *head;

    while (temp != NULL && temp->valor != valorRef)
    {
        temp = temp->valor;
    }
    Node *novo = (Node *)malloc(sizeof(Node));

    if (novo != NULL)
    {
        novo->valor = valor;
        novo->prox = temp->prox;
        novo->ant = temp;
        if (temp->prox != NULL)
        {
            temp->prox->ant = novo;
        }
        temp->prox = novo;
    }
}

void RemoverComeco(Node **head)
{
    if (head == NULL) 
    {
        printf("Lista vazia");
        return;
    }
    if (*head != NULL) // se tive algum node
    {
        Node *aux = *head; //aux pega o ponteiro de head (do primeiro)
        *head = aux->prox; // a nova head vai ser o aux-> prox elemento
        free(aux); // libera o aux, head antiga

        if (head != NULL) // se a head for diferente de NULL, ainda tem elementos
        { //
            (*head)->ant = NULL;  // o head novo vai ter o ant NULL
        }
    }
}

void RemoverFinalPenultimo(Node ** head){
    if(head == NULL){
        printf("LISTA VAZIA");
        return;
    }
    if((*head)->prox == NULL){
        free(*head); // libera o node 
        *head = NULL; // deixa apontando para nulo o ponteiro, lista vazia
        return;// retorna
    }
    if(*head != NULL){ // se não for o ultimo
        Node *aux = *head;
        while(aux->prox->prox != NULL ){ // parando no penultimo node
            aux = aux ->prox;
        }
        free(aux->prox);
        aux->prox = NULL;
    }
}

void RemoverFinalUltimo(Node ** head){
    if(head == NULL) return;

    if((*head)->prox == NULL){ // ULTIMO NODE A SER REMOVIDO
        free(*head);
        *head = NULL;
        return;
    }
    if(*head != NULL){
        Node *aux = *head;
        while(aux->prox != NULL){
            aux = aux->prox;
        }
        aux->ant->prox = NULL; // o node anterior o penultimo -> prox vai apontar p nulo
        free(aux); // libera o aux
    }
}

void RemoverMeio(Node **head, int valorRef){
    Node *aux = *head;
    if(head == NULL) return;

    while(aux != NULL && aux->valor != valorRef){
        aux = aux->prox;
    }
    if(aux == NULL){
        return;
    }
    if(aux == *head){
        RemoverComeco(head);
    }
    if(aux->prox == NULL){
        RemoverFinalUltimo(head);
    }
    aux->ant->prox = aux->prox->prox;
    free(aux);
}

void excluirIntervalo(Node **head, Node **tail, int delimitador01, int delimitador02){
    if(head == NULL && *head == NULL){
        printf("Erro: A operacao falhou pois a lista esta vazia.\n");
        return;
    }
    if((*head)->prox == NULL || (*head)->prox->prox == NULL){
        printf("Erro: A operacao falhou pois a lista tem menos de dois elementos");
    }
    Node *nodeStart = *head;
    while(nodeStart != NULL && nodeStart->valor != delimitador01){
        nodeStart = nodeStart->prox;
    }
    if(nodeStart == NULL){
        printf("Erro: Delimitador 01 (%d) nao foi encontrado na lista.\n", delimitador01);
        return;
    }
    Node *nodeEnd = nodeStart->prox;
    int nodesEntreDelimitadores = 0;
    while(nodeEnd != NULL && nodeEnd->valor != delimitador02){
        nodesEntreDelimitadores++;
        nodeEnd = nodeEnd->prox;
    }
    if(nodeEnd == NULL){
        printf("Erro: Delimitador 02 (%d) nao foi encontrado na lista.\n", delimitador02);
        return;
    }
    if(nodesEntreDelimitadores == 0){
        printf("Nenhum node encontrado entre os delimitadores %d e %d.\n", delimitador01, delimitador02);
        return;
    }

    Node *atual = nodeStart->prox;
    while(atual != nodeEnd){
        Node *temp = atual;
        atual = atual->prox;
        free(temp);
    }
    nodeStart->prox = nodeEnd;
    nodeEnd->ant = nodeStart;

    printf("Sucesso: Os nos entre %d e %d foram removidos corretamente.\n", delimitador01, delimitador02);
}





// Função solicitada
void excluirIntervalo(Node **head, Node **tail, int delimitador01, int delimitador02) {
    // 1. Restrição: A lista não pode estar vazia e deve conter mais de dois elementos.
    if (*head == NULL || *tail == NULL) {
        printf("Erro: A lista esta vazia.\n");
        return;
    }
    
    if (*head == *tail || (*head)->prox == *tail) {
        printf("Erro: A lista deve conter mais de dois elementos.\n");
        return;
    }

    // 2. Buscar o delimitador01
    Node *d1 = *head;
    while (d1 != NULL && d1->valor != delimitador01) {
        d1 = d1->prox;
    }

    if (d1 == NULL) {
        printf("Erro: O delimitador01 (%d) nao foi encontrado na lista.\n", delimitador01);
        return;
    }

    // 3. Restrição: Buscar o delimitador02 (deve aparecer APÓS o delimitador01)
    Node *d2 = d1->prox;
    while (d2 != NULL && d2->valor != delimitador02) {
        d2 = d2->prox;
    }

    if (d2 == NULL) {
        printf("Erro: O delimitador02 (%d) nao foi encontrado apos o delimitador01.\n", delimitador02);
        return;
    }

    // 4. Restrição: Deve haver ao menos um nó entre eles
    if (d1->prox == d2) {
        printf("Erro: Nao ha nos entre os delimitadores para realizar a remocao.\n");
        return;
    }

    // 5. Remover todos os nós localizados entre delimitador01 e delimitador02
    Node *atual = d1->prox;
    Node *temp;

    while (atual != d2) {
        temp = atual;
        atual = atual->prox;
        free(temp); // Libera a memória do nó intermediário
    }

    // 6. Reconectar a lista duplamente encadeada (ligar d1 direto no d2)
    d1->prox = d2;
    d2->ant = d1;
    
    printf("Nos entre %d e %d removidos com sucesso!\n", delimitador01, delimitador02);
}