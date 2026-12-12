#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "treap.h"

void mostrar(No *raiz) {
    printf("\n");
    if (raiz == NULL)
        printf("(arvore vazia)\n");
    else
        imprimir(raiz, 0);
}

int main() {
    No *raiz = NULL;
    No *achado;
    int op, chave, prioridade;

    srand(time(NULL));

    do {
        printf("\n1 - Inserir\n2 - Remover\n3 - Buscar\n4 - Inserir com prioridade\n0 - Sair\nOpcao: ");
        if (scanf("%d", &op) != 1)
            break;

        if (op >= 1 && op <= 4) {
            printf("Chave: ");
            if (scanf("%d", &chave) != 1)
                break;
        }

        switch (op) {
        case 1:
        case 4:
            if (op == 4) {
                printf("Prioridade: ");
                if (scanf("%d", &prioridade) != 1)
                    break;
            } else {
                prioridade = rand() % 100;
            }

            if (buscar(raiz, chave) != NULL) {
                printf("Chave %d ja existe\n", chave);
            } else {
                raiz = inserir(raiz, chave, prioridade);
                printf("Chave %d inserida com prioridade %d\n", chave, prioridade);
            }
            mostrar(raiz);
            break;

        case 2:
            if (buscar(raiz, chave) == NULL) {
                printf("Chave %d nao encontrada\n", chave);
            } else {
                raiz = remover(raiz, chave);
                printf("Chave %d removida\n", chave);
            }
            mostrar(raiz);
            break;

        case 3:
            achado = buscar(raiz, chave);
            if (achado != NULL)
                printf("Chave %d encontrada (prioridade %d)\n", achado->chave, achado->prioridade);
            else
                printf("Chave %d nao encontrada\n", chave);
            mostrar(raiz);
            break;

        case 0:
            break;

        default:
            printf("Opcao invalida\n");
        }
    } while (op != 0);

    liberar(raiz);
    return 0;
}
