#include <stdio.h>
#include <stdlib.h>

typedef struct Arv {
  int chave;
  struct Arv *esq;
  struct Arv *dir;
} Arv;

void inserir(Arv **raiz, int num);
void inordem(Arv *raiz);
void posordem(Arv *raiz);
void preordem(Arv *raiz);
int busca(Arv *raiz, int n);
void remover(Arv **pRaiz, int numero);
Arv *MaiorDireita(Arv **no);

int main() {
  Arv *raiz = NULL;

  inserir(&raiz, 48);
  inserir(&raiz, 30);
  inserir(&raiz, 82);
  inserir(&raiz, 15);
  inserir(&raiz, 37);
  inserir(&raiz, 61);
  inserir(&raiz, 98);

  printf("\nPRE-ordem:");
  preordem(raiz);

  printf("\nIN-ordem:");
  inordem(raiz);

  printf("\nPOS-ordem:");
  posordem(raiz);
  printf("\n\n");

  if (busca(raiz,15)) {
    printf("\nO numero está na arvore!\n");
  } else {
    printf("O numero NAO está na arvore!\n");
  }

  printf("\nPre-ordem:");
  preordem(raiz);
  printf("\n");

  remover(&raiz, 30);

  printf("\nPrint após remoção (Pre-ordem):");
  preordem(raiz);
  printf("\n");

  return 0;
}

void preordem(Arv *raiz) {
  if (raiz != NULL) {
    printf("%d ", raiz->chave);
    preordem(raiz->esq);
    preordem(raiz->dir);
  }
}

void inordem(Arv *raiz) {
  if (raiz != NULL) {
    inordem(raiz->esq);
    printf("%d ", raiz->chave);
    inordem(raiz->dir);
  }
}

void posordem(Arv *raiz) {
  if (raiz != NULL) {
    posordem(raiz->esq);
    posordem(raiz->dir);
    printf("%d ", raiz->chave);
  }
}

void inserir(Arv **raiz, int n) {
  if (*raiz == NULL) {
    *raiz = (Arv *)malloc(sizeof(Arv));
    (*raiz)->esq = NULL;
    (*raiz)->dir = NULL;
    (*raiz)->chave = n;
  } else {
    if (n < (*raiz)->chave) {
      inserir(&(*raiz)->esq, n);
    }
    else if (n > (*raiz)->chave) {
      inserir(&(*raiz)->dir, n);
    }
  }
}

int busca(Arv *raiz, int n) {
  if (raiz == NULL)
    return 0;
  else if (raiz->chave == n)
    return 1;
  else if (n < raiz->chave)
    busca(raiz->esq, n);
  else
    busca(raiz->dir, n);
}


Arv *MaiorDireita(Arv **no) {
  if ((*no)->dir != NULL)
    return MaiorDireita(&(*no)->dir);
  else {
    Arv *aux = *no;
    if ((*no)->esq != NULL) {
      *no = (*no)->esq;
    } else {
      *no = NULL;
    }
    return aux;
  }
}

void remover(Arv **pRaiz, int numero) {
  if (*pRaiz == NULL) {
    printf("Numero nao existe na arvore!");
    return;
  }
  if (numero < (*pRaiz)->chave)
    remover(&(*pRaiz)->esq, numero);
  else if (numero > (*pRaiz)->chave)
    remover(&(*pRaiz)->dir, numero);
  else {
    Arv *pAux = *pRaiz;
    // 01 - no sem filhos
    if (((*pRaiz)->esq == NULL) && ((*pRaiz)->dir == NULL)) {
      free(pAux);
      (*pRaiz) = NULL;
    } else {
      // 02 - no com filho direito
      if ((*pRaiz)->esq == NULL) {
        (*pRaiz) = (*pRaiz)->dir;
        pAux->dir = NULL;
        free(pAux);
      } else {
        // 02 - no com filho esquerdo
        if ((*pRaiz)->dir == NULL) {
          (*pRaiz) = (*pRaiz)->esq;
          pAux->esq = NULL;
          free(pAux);
        } else {
          // 03 - no com dois filhos
          pAux = MaiorDireita(&(*pRaiz)->esq);
          pAux->esq = (*pRaiz)->esq;
          pAux->dir = (*pRaiz)->dir;
          free(*pRaiz);
          *pRaiz = pAux;
        }
      }
    }
  }
}