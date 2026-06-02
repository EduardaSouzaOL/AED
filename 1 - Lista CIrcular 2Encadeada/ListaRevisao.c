#include <stdio.h>
#include <stdlib.h>

// Definição da estrutura do nó para a Lista Circular Duplamente Encadeada
typedef struct Node {
    int data;
    struct Node *ant;
    struct Node *prox;
} Node;

// ==========================================
// RESOLUÇÃO DA QUESTÃO 06
// ==========================================
void sequencia(Node *head, Node *tail) {
    // Verifica se a lista está completamente vazia
    if (head == NULL) {
        printf("Tamanho da lista é insuficiente :(\n");
        return;
    }

    // 1. Contar o número de nós na lista
    int count = 0;
    Node *temp = head;
    do {
        count++;
        temp = temp->prox;
    } while (temp != head && count < 4); // Para de contar se já chegou a 4 (otimização)

    // 2. Verificar a condição de tamanho mínimo
    if (count < 4) {
        printf("Tamanho da lista é insuficiente :(\n");
        return;
    }

    // 3. Percorrer a lista e buscar os elementos que atendem à condição
    Node *atual = head;
    int encontrou = 0;
    
    printf("Elementos precedidos por dois impares: ");
    do {
        // Como é circular duplamente encadeada, o 'prev' do 'head' aponta para o 'tail'.
        // Podemos acessar os dois anteriores com segurança.
        // A condição % 2 != 0 verifica se o número é ímpar.
        if ((atual->ant->data % 2 != 0) && (atual->ant->ant->data % 2 != 0)) {
            printf("%d ", atual->data);
            encontrou = 1;
        }
        atual = atual->prox;
    } while (atual != head);

    if (!encontrou) {
        printf("Nenhum");
    }
    printf("\n");
}

// ==========================================
// FUNÇÃO AUXILIAR: Inserção no Final (Refere-se à Questão 05)
// ==========================================
void inserirFinal(Node **head, Node **tail, int valor) {
    Node *novo = (Node *)malloc(sizeof(Node));
    novo->data = valor;

    if (*head == NULL) {
        // Inserção do primeiro elemento
        *head = novo;
        *tail = novo;
        novo->prox = novo;
        novo->ant = novo;
    } else {
        // Inserção dos demais elementos
        (*tail)->prox = novo;
        novo->ant = *tail;
        novo->prox = *head;
        (*head)->ant = novo;
        *tail = novo;
    }
}

// ==========================================
// MAIN PARA TESTES
// ==========================================
int main() {
    Node *head = NULL;
    Node *tail = NULL;

    // --- TESTE 1: Lista insuficiente (< 4 nós) ---
    printf("--- TESTE 1 ---\n");
    inserir(&head, &tail, 3);
    inserir(&head, &tail, 5);
    inserir(&head, &tail, 8);
    sequencia(head, tail); // Deve imprimir a mensagem de erro.


    // --- TESTE 2: Lista válida com a condição ---
    // Adicionando mais elementos à lista do teste 1
    // Lista atual: 3 -> 5 -> 8 -> 10 -> 7 -> 9 -> 4
    printf("\n--- TESTE 2 ---\n");
    inserir(&head, &tail, 10);
    inserir(&head, &tail, 7);
    inserir(&head, &tail, 9);
    inserir(&head, &tail, 4);
    
    // Analisando a lista: [3, 5, 8, 10, 7, 9, 4] (Circular)
    // - O '8' é precedido por '5' e '3' (ambos ímpares). -> IMPRIME 8
    // - O '4' é precedido por '9' e '7' (ambos ímpares). -> IMPRIME 4
    // - O '3' (head) é precedido pelo tail '4' (par) e '9' (ímpar). Não imprime.
    
    sequencia(head, tail); // Deve imprimir 8 e 4.

    return 0;
}