#include <stdio.h>
#include <stdlib.h>

// Definição do struct conforme a imagem
typedef struct Node {
    char letra;
    struct Node *prox;
    struct Node *ant;
} Node;

// Função que verifica se a lista forma um palíndromo
int verificaPalindromo(Node *inicio) {
    
    // Tratamento de exceção: Lista vazia
    if (inicio == NULL) {
        printf("Excecao: A lista esta vazia.\n");
        return -1; 
    }

    // Contar os elementos da lista (sem usar arrays)
    int quantidade = 0;
    Node *atual = inicio;
    
    // Percorre a lista até dar a volta completa (circular)
    do {
        quantidade++;
        atual = atual->prox;
    } while (atual != inicio);

    // Tratamento de exceção: Menos de 3 elementos
    if (quantidade < 3) {
        printf("Excecao: A lista possui menos de 3 elementos.\n");
        return -1; 
    }

    // Configurando os ponteiros para a verificação
    Node *esq = inicio;           // Aponta para o primeiro elemento (Esquerda)
    Node *dir = inicio->ant;      // Aponta para o último elemento (Direita) - propriedade da lista circular

    // Verificação do Palíndromo
    // Só precisamos percorrer até a metade da lista, comparando as extremidades
    for (int i = 0; i < quantidade / 2; i++) {
        // Se as letras nas extremidades forem diferentes, não é palíndromo
        if (esq->letra != dir->letra) {
            return 0; 
        }
        // Move os ponteiros em direção ao centro da palavra
        esq = esq->prox;
        dir = dir->ant;
    }

    // Se passou por todo o laço sem retornar 0, então é um palíndromo
    return 1;
}