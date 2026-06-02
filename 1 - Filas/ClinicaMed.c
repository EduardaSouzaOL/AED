#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char nome[30];
    struct Node *prox;
} Node;

Node *head = NULL;
Node *tail = NULL;
int pacientesAtendidos = 0;

void incluirPaciente() {
    Node *novoPaciente = (Node*) malloc(sizeof(Node));
    
    if (novoPaciente == NULL) {
        printf("\nErro: Sem memoria suficiente!\n");
        return;
    }

    printf("\nDigite o nome do paciente: ");
    fgets(novoPaciente->nome, 30, stdin); 
    novoPaciente->nome[strcspn(novoPaciente->nome, "\n")] = '\0'; 

    novoPaciente->prox = NULL; 

    if (head == NULL) {
        head = novoPaciente;
        tail = novoPaciente;
    } else {
        tail->prox = novoPaciente;
        tail = novoPaciente;
    }

    printf("\n-> Paciente '%s' adicionado a fila com sucesso!\n", novoPaciente->nome);
}

void realizarAtendimento() {
    if (head == NULL) {
        printf("\nNao ha pacientes na fila para atender!\n");
        return;
    }

    Node *pacienteAtendido = head;

    printf("\n-> Atendendo o paciente: %s\n", pacienteAtendido->nome);

    head = head->prox;

    if (head == NULL) {
        tail = NULL;
    }

    free(pacienteAtendido);
    pacientesAtendidos++;
}

void consultarPosicao() {
    if (head == NULL) {
        printf("\nA fila esta vazia no momento.\n");
        return;
    }

    char nomeBusca[30];
    printf("\nDigite o nome do paciente para consultar a posicao: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0'; 

    Node *atual = head;
    int posicao = 1;
    int encontrado = 0;

    while (atual != NULL) {
        if (strcmp(atual->nome, nomeBusca) == 0) {
            printf("\n-> O paciente '%s' esta na posicao %d da fila.\n", nomeBusca, posicao);
            encontrado = 1;
            break;
        }
        
        atual = atual->prox;
        posicao++;
    }

    if (encontrado == 0) {
        printf("\n-> Paciente '%s' nao encontrado na fila.\n", nomeBusca);
    }
}

void removerPorPosicao() {
    if (head == NULL) {
        printf("\nA fila ja esta vazia.\n");
        return;
    }

    int pos;
    printf("\nDigite a posicao do paciente que deseja remover: ");
    scanf("%d", &pos);
    getchar();

    if (pos <= 0) {
        printf("\n-> Posicao invalida!\n");
        return;
    }

    Node *atual = head;
    Node *anterior = NULL;

    if (pos == 1) {
        head = atual->prox;
        
        if (head == NULL) {
            tail = NULL;
        }
        
        printf("\n-> Paciente '%s' (posicao 1) removido da fila.\n", atual->nome);
        free(atual);
        return;
    }

    int contador = 1;
    while (atual != NULL && contador < pos) {
        anterior = atual;
        atual = atual->prox;
        contador++;
    }

    if (atual == NULL) {
        printf("\n-> A posicao %d nao existe na fila atual.\n", pos);
        return;
    }

    anterior->prox = atual->prox;

    if (atual == tail) {
        tail = anterior;
    }

    printf("\n-> Paciente '%s' (posicao %d) removido da fila.\n", atual->nome, pos);
    free(atual);
}

int main() {
    int opcao;

    do {
        printf("\nClinica Medica\n");
        printf("==============\n");
        printf("(1) Incluir paciente\n");
        printf("(2) Realizar atendimento do paciente (remocao do paciente)\n");
        printf("(3) Consultar a posicao atual do paciente pelo nome\n");
        printf("(4) Exibir a quantidade de pacientes ja atendidos\n");
        printf("(5) Remover paciente por posicao\n");
        printf("(6) Sair\n");
        printf("\nEscolha uma opcao: ");
        
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                incluirPaciente();
                break;
            case 2:
                realizarAtendimento();
                break;
            case 3:
                consultarPosicao();
                break;
            case 4:
                printf("\n-> Quantidade de pacientes ja atendidos: %d\n", pacientesAtendidos);
                break;
            case 5:
                removerPorPosicao();
                break;
            case 6:
                printf("\n-> Encerrando o sistema da clinica...\n");
                break;
            default:
                printf("\n-> Opcao invalida! Tente novamente.\n");
        }

    } while(opcao != 6);

    return 0;
}