#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Pessoa { 
    char nome[30];
    struct Pessoa *prox; 
} Pessoa;


Pessoa* criarPessoa(const char* nome) {
    Pessoa* novaPessoa = (Pessoa*)malloc(sizeof(Pessoa));
    if (novaPessoa == NULL) {
        printf("Erro de alocacao de memoria.\n");
        exit(1);
    }
    strcpy(novaPessoa->nome, nome);
    novaPessoa->prox = NULL;
    return novaPessoa;
}


void inserirFila(Pessoa **fila, const char* nome) {
    Pessoa* nova = criarPessoa(nome);
    if (*fila == NULL) {
        *fila = nova; // Fila estava vazia
    } else {
        Pessoa* aux = *fila;
        // Percorre até o último nó
        while (aux->prox != NULL) {
            aux = aux->prox;
        }
        aux->prox = nova;
    }
}


void pushPilha(Pessoa **pilha, const char* nome) {
    Pessoa* nova = criarPessoa(nome);
    nova->prox = *pilha;
    *pilha = nova;
}


void exibirEstrutura(Pessoa *estrutura, const char* nomeDaEstrutura) {
    printf("%s:\n", nomeDaEstrutura);
    Pessoa* aux = estrutura;
    if (aux == NULL) {
        printf("  (Vazia)\n");
    }
    while (aux != NULL) {
        printf("  [%s] ", aux->nome);
        aux = aux->prox;
    }
    printf("\n\n");
}

int main() {
    // a) Crie duas filas (FL1, FL2) e duas pilhas (PL1, PL2)
    Pessoa *FL1 = NULL;
    Pessoa *FL2 = NULL;
    Pessoa *PL1 = NULL;
    Pessoa *PL2 = NULL;

    // b) Insira nas filas FL1 e FL2 10 nós (em cada uma delas)
    char buffer[30];
    for (int i = 1; i <= 10; i++) {
        // Gerando nomes genéricos para as filas
        sprintf(buffer, "F1_Nome_%02d", i);
        inserirFila(&FL1, buffer);

        sprintf(buffer, "F2_Nome_%02d", i);
        inserirFila(&FL2, buffer);
    }

    // c) Concatene as filas FL1 e FL2, armazenando o resultado na Pilha PL1
    // Copiando FL1 para PL1
    Pessoa *aux = FL1;
    while (aux != NULL) {
        pushPilha(&PL1, aux->nome);
        aux = aux->prox;
    }
    // Copiando FL2 para PL1 logo em seguida (Concatenando)
    aux = FL2;
    while (aux != NULL) {
        pushPilha(&PL1, aux->nome);
        aux = aux->prox;
    }

    // d) Intercale as filas FL1 e FL2, armazenando o resultado na Pilha PL2
    Pessoa *aux1 = FL1;
    Pessoa *aux2 = FL2;
    
    // Pega um de cada fila enquanto houver elementos
    while (aux1 != NULL || aux2 != NULL) {
        if (aux1 != NULL) {
            pushPilha(&PL2, aux1->nome);
            aux1 = aux1->prox;
        }
        if (aux2 != NULL) {
            pushPilha(&PL2, aux2->nome);
            aux2 = aux2->prox;
        }
    }


    printf("--- DADOS DAS ESTRUTURAS ---\n\n");
    exibirEstrutura(FL1, "Fila 1 (FL1 - Original)");
    exibirEstrutura(FL2, "Fila 2 (FL2 - Original)");

    exibirEstrutura(PL1, "Pilha 1 (PL1 - Concatenacao de FL1 e FL2)");
    exibirEstrutura(PL2, "Pilha 2 (PL2 - Intercalacao de FL1 e FL2)");

    return 0;
}