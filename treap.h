#ifndef TREAP_H
#define TREAP_H

typedef struct no {
    int chave;
    int prioridade;
    struct no *esq;
    struct no *dir;
} No;

//  rotacoes usadas pra manter a propriedade de heap
No *rotacaoDireita(No *raiz);
No *rotacaoEsquerda(No *raiz);

No *novoNo(int chave);
No *inserir(No *raiz, int chave, int prioridade);
No *remover(No *raiz, int chave);
No *buscar(No *raiz, int chave);

void imprimir(No *raiz, int nivel);
void liberar(No *raiz);

#endif
