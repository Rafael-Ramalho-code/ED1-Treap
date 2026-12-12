#include <stdio.h>
#include <stdlib.h>
#include "treap.h"

// -- rotacoes --

No *rotacaoDireita(No *raiz) {
    No *aux = raiz->esq;
    raiz->esq = aux->dir;
    aux->dir = raiz;
    return aux;
}

No *rotacaoEsquerda(No *raiz) {
    No *aux = raiz->dir;
    raiz->dir = aux->esq;
    aux->esq = raiz;
    return aux;
}

// -- insercao --

No *novoNo(int chave) {
    No *novo = malloc(sizeof(No));
    novo->chave = chave;
    novo->prioridade = rand() % 100;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No *inserir(No *raiz, int chave, int prioridade) {
    if (raiz == NULL) {
        No *novo = novoNo(chave);
        novo->prioridade = prioridade;
        return novo;
    }

    if (chave < raiz->chave) {
        raiz->esq = inserir(raiz->esq, chave, prioridade);
        if (raiz->esq->prioridade > raiz->prioridade)
            raiz = rotacaoDireita(raiz);
    } else if (chave > raiz->chave) {
        raiz->dir = inserir(raiz->dir, chave, prioridade);
        if (raiz->dir->prioridade > raiz->prioridade)
            raiz = rotacaoEsquerda(raiz);
    }

    return raiz;
}

// -- remocao --

No *remover(No *raiz, int chave) {
    if (raiz == NULL)
        return NULL;

    if (chave < raiz->chave) {
        raiz->esq = remover(raiz->esq, chave);
    } else if (chave > raiz->chave) {
        raiz->dir = remover(raiz->dir, chave);
    } else if (raiz->esq == NULL) {
        No *aux = raiz->dir;
        free(raiz);
        return aux;
    } else if (raiz->dir == NULL) {
        No *aux = raiz->esq;
        free(raiz);
        return aux;
    } else if (raiz->esq->prioridade > raiz->dir->prioridade) {
        raiz = rotacaoDireita(raiz);
        raiz->dir = remover(raiz->dir, chave);
    } else {
        raiz = rotacaoEsquerda(raiz);
        raiz->esq = remover(raiz->esq, chave);
    }

    return raiz;
}

// -- busca --

No *buscar(No *raiz, int chave) {
    while (raiz != NULL && raiz->chave != chave) {
        if (chave < raiz->chave)
            raiz = raiz->esq;
        else
            raiz = raiz->dir;
    }
    return raiz;
}

// -- impressao e liberacao --

void imprimir(No *raiz, int nivel) {
    if (raiz == NULL)
        return;

    imprimir(raiz->dir, nivel + 1);
    for (int i = 0; i < nivel; i++)
        printf("        ");
    printf("%d (%d)\n", raiz->chave, raiz->prioridade);
    imprimir(raiz->esq, nivel + 1);
}

void liberar(No *raiz) {
    if (raiz == NULL)
        return;

    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);
}
