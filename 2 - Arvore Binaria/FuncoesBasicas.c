#include <stdio.h>


typedef struct Arv{
    int chave;
    struct Arv *esq;
    struct Arv *dir;
}Arv;


void Inserir(Arv**raiz, int n){
    if(*raiz == NULL){
        *raiz = (Arv *)malloc(sizeof(Arv));
        (*raiz)->esq = NULL;
        (*raiz)->dir = NULL;
        (*raiz)->chave = n;
    }else{
        if(n < (*raiz)->chave){
            Inserir(& (*raiz)->esq, n);
        }else{
            if(n > (*raiz)->chave){
                Inserir(& (*raiz)->dir,n);
            }
        }
    }
}

// primeiro a raiz, depois esquerda e depois direita
void preOrdem(Arv*raiz){
    if(raiz != NULL){
    printf("Raiz valor: %d ", raiz->chave);
    preOrdem(raiz->esq);
    preOrdem(raiz->dir);
    }
}

void InOrdem(Arv *raiz){
    if(raiz != NULL){
        InOrdem(raiz->esq);
        printf("Raiz valor: %d", raiz->chave);
        InOrdem(raiz->dir);
    }
}

void PosOrdem(Arv *raiz){
    if(raiz != NULL){
        PosOrdem(raiz->esq);
        PosOrdem(raiz->dir);
        printf("Raiz valor %d", raiz->chave);
    }
}
