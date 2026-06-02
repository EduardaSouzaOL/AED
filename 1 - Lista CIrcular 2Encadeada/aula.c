#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int valor;
  struct Node *prox;
  struct Node *ant;
} Node;

void inserir(Node **head, Node **tail, int valor);
void imprimirInverso(Node *head, Node *tail);
void remover(Node **head, Node **tail);

// funções iguais - ListSimplismCirc
void imprimir(Node *head, Node *tail);
int tamanho(Node *head, Node *tail);

int main() {
  Node *head = NULL;
  Node *tail = NULL;
  // Criação da lista
  imprimir(head, tail);

  // inserção de nós
  inserir(&head, &tail, 60);
  inserir(&head, &tail, 45);
  inserir(&head, &tail, 27);

  // impressão da lista
  imprimir(head, tail);

  // tamanho da lista
  printf("\nTamanho: %d \n", tamanho(head, tail));

  printf("\nImpressão Inversa: ");
  // impressão da lista inversa
  imprimirInverso(head, tail);

  // remocao de elemento
  remover(&head, &tail);

  printf("\n\nApós Remoção: ");
  imprimir(head, tail);
}

// insere um novo nó na lista
void inserir(Node **head, Node **tail, int valor) {
  Node *novo = (Node *)malloc(sizeof(Node));
  novo->valor = valor;

  if (*head == NULL) {
    *head = *tail = novo;
    novo->ant = novo->prox = novo;
  } else {
    novo->prox = *head;
    novo->ant = *tail;
    (*head)->ant = (*tail)->prox = novo;
    *head = novo;
  }
}

// imprime toda a lista na ordem inversa
void imprimirInverso(Node *head, Node *tail) {
  if (head != NULL) {
    do {
      printf("%d ", tail->valor);
      tail = tail->ant;
    } while (head != tail->prox);
  }
}

// Remove o elemento na primeira posição
void remover(Node **head, Node **tail) {
  if (*head != NULL) {
    Node *aux = *head;
    if (*head == *tail) {
      *head = *tail = NULL;
    } else {
      *head = aux->prox;
      (*head)->ant = *tail;
      (*tail)->prox = *head;
    }
    free(aux);
  }
}

//***************Funções em Comum com a Lista Sim. Enc. Circular***************

// imprime toda a lista
void imprimir(Node *head, Node *tail) {
  if (head != NULL) {
    do {
      printf("%d ", head->valor);
      head = head->prox;
    } while (head != tail->prox);
  }
}

// retorna o tamanho da lista
int tamanho(Node *head, Node *tail) {
  int contador = 0;
  if (head != NULL) {
    do {
      head = head->prox;
      contador++;
    } while (head != tail->prox);
  }
  return (contador);
}

void inserir_posicao(Node **head, int valor, int pos) {
    // 1. Tratar erro de posição inválida (menor que 1)
    if (pos < 1) {
        printf("Erro: A posição inicia em 1. Posição %d é inválida.\n", pos);
        return;
    }


    Node *novo = (Node *)malloc(sizeof(Node));
    if (novo == NULL) {
        printf("Erro: Falha na alocação de memória.\n");
        return;
    }
    novo->valor = valor;

 
    if (*head == NULL) {
      
        novo->prox = novo;
        novo->ant = novo;
        *head = novo;
        return;
    }

 
    if (pos == 1) {
        Node *ultimo = (*head)->ant;

        novo->prox = *head;
        novo->ant = ultimo;

        ultimo->prox = novo;
        (*head)->ant = novo;

        *head = novo; 
        return;
    }

   
    Node *temp = *head;

    for (int i = 1; i < pos - 1; i++) {
 
        if (temp->prox == *head) {
            break; 
        }
        temp = temp->prox;
    }
    Node *prox_no = temp->prox;

    novo->prox = prox_no;
    novo->ant = temp;

    temp->prox = novo;
    prox_no->ant = novo;
}

// Função para remover um nó de uma determinada posição
void removerDaPosicao(Node **head, int posicao) {
    // 1. Tratamento de Erro: Lista vazia
    if (*head == NULL) {
        printf("Erro: A lista esta vazia. Nao ha elementos para remover.\n");
        return;
    }

    // 2. Tratamento de Erro: Posição inválida
    if (posicao < 1) {
        printf("Erro: Posicao invalida. A posicao deve iniciar em 1.\n");
        return;
    }

    Node *atual = *head;
    Node *alvo = NULL;
    int cont = 1;

    // 3. Caso especial: Lista com apenas 1 elemento
    if (atual->prox == atual) {
        alvo = atual;
        *head = NULL; // A lista ficará vazia
    } else {
        // Percorrer a lista para encontrar a posição
        // Paramos se alcançarmos a posição desejada OU se dermos a volta completa
        while (cont < posicao && atual->prox != *head) {
            atual = atual->prox;
            cont++;
        }

        // 4. Regra: Se a posição não existir (for maior que o tamanho da lista)
        if (cont < posicao) {
            // O nó a ser removido deve ser o do final.
            // Em uma lista circular, o último nó é o anterior ao head.
            alvo = (*head)->ant;
            printf("Aviso: Posicao %d nao encontrada. Removendo o ultimo no da lista.\n", posicao);
        } else {
            // Caso contrário, encontramos a posição exata
            alvo = atual;
        }

        // 5. Atualização dos ponteiros para isolar o nó alvo
        alvo->ant->prox = alvo->prox;
        alvo->prox->ant = alvo->ant;

        // Se o nó a ser removido for o primeiro (head), precisamos atualizar o ponteiro head
        if (alvo == *head) {
            *head = alvo->prox;
        }
    }

    printf("Sucesso: No com valor %d removido.\n", alvo->valor);
    
    // Libera a memória do nó isolado
    free(alvo);
}