#include <stdio.h>

// Função de busca linear array
int buscaLinear(int arr[], int n, int x)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == x)
        {
            return i;
        }
    }
    return -1;
}
// Função de busca linear lista encadeada

typedef struct
{
    int valor;
    struct Node *prox;
} Node;

int buscalinear(Node *head, int elemento)
{
    int contador = 0;
    while (head != NULL)
    {
        if (head->valor == elemento)
        {

            return contador;
        }
        head = head->prox;
        contador++;
    }
    return -1;
}

int main()
{
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    int x = 3;
    int resultado = buscaLinear(arr, n, x);
    if (resultado != -1)
    {
        printf("Elemento encontrado no índice: %d\n", resultado);
    }
    else
    {
        printf("Elemento não encontrado.\n");
    }

    // Exemplo de uso da busca linear em lista encadeada
    Node *head = NULL;
    // Adicionar elementos à lista encadeada (omitir para simplicidade)
    // ...

    int elemento = 3;
    int resultadoLista = buscalinear(head, elemento);
    if (resultadoLista != -1)
    {
        printf("Elemento encontrado na posição: %d\n", resultadoLista);
    }
    else
    {
        printf("Elemento não encontrado na lista encadeada.\n");
    }

    return 0;
}