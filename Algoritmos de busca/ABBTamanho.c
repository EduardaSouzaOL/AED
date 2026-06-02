#include <stdio.h>

// Definição da estrutura do nó da árvore binária
typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

// Função recursiva para calcular a altura da árvore
int altura(No *raiz) {
    // Caso base: se a árvore/subárvore estiver vazia
    if (raiz == NULL) {
        return -1; 
        /* Nota: Retornamos -1 assumindo que a altura de uma árvore 
           apenas com o nó raiz é 0. Se a sua disciplina considera a 
           altura da raiz como 1 (contando os nós em vez das arestas), 
           mude este retorno para 0. */
    }

    // Chamadas recursivas para calcular a altura das subárvores esquerda e direita
    int altura_esq = altura(raiz->esq);
    int altura_dir = altura(raiz->dir);

    // Retorna a maior altura entre os dois lados, somando 1 (o próprio nó)
    if (altura_esq > altura_dir) {
        return altura_esq + 1;
    } else {
        return altura_dir + 1;
    }
} 