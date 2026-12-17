// Testes da treap: faz milhares de inserções e remoções aleatórias e, depois de cada
// operação, confere as duas propriedades (árvore de busca pelas chaves e heap de máximo
// pelas prioridades) e compara o conteúdo com um vetor de controle.
// Compilar: gcc -Wall -Wextra -fsanitize=address,undefined testes.c treap.c -o testes

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "treap.h"

#define MAX_CHAVE 500
#define OPERACOES 20000

static int falhas = 0;

#define CONFERE(cond, msg) do { if (!(cond)) { printf("FALHOU: %s (linha %d)\n", msg, __LINE__); falhas++; } } while (0)

// devolve 1 se todas as chaves estão entre min e max (exclusivo) e o heap vale em toda a subárvore
static int valida(No *raiz, long min, long max) {
    if (raiz == NULL)
        return 1;
    if (raiz->chave <= min || raiz->chave >= max)
        return 0;
    if (raiz->esq && raiz->esq->prioridade > raiz->prioridade)
        return 0;
    if (raiz->dir && raiz->dir->prioridade > raiz->prioridade)
        return 0;
    return valida(raiz->esq, min, raiz->chave) && valida(raiz->dir, raiz->chave, max);
}

static int contar(No *raiz) {
    return raiz == NULL ? 0 : 1 + contar(raiz->esq) + contar(raiz->dir);
}

static int altura(No *raiz) {
    if (raiz == NULL)
        return 0;
    int e = altura(raiz->esq), d = altura(raiz->dir);
    return 1 + (e > d ? e : d);
}

static void teste_exemplo_do_readme(void) {
    // mesmas operações do exemplo.txt
    int chaves[] = {20, 30, 40, 50, 60, 70, 80};
    int prioridades[] = {20, 70, 60, 90, 30, 80, 50};
    No *raiz = NULL;

    for (int i = 0; i < 7; i++)
        raiz = inserir(raiz, chaves[i], prioridades[i]);

    CONFERE(raiz->chave == 50, "a chave com maior prioridade vira a raiz");
    CONFERE(buscar(raiz, 40) != NULL && buscar(raiz, 40)->prioridade == 60, "busca acha a chave 40");
    CONFERE(buscar(raiz, 55) == NULL, "busca não acha chave que não existe");

    raiz = remover(raiz, 50);
    CONFERE(raiz->chave == 70, "depois de remover a raiz, a de prioridade 80 sobe");
    CONFERE(contar(raiz) == 6, "sobram 6 nós");
    CONFERE(valida(raiz, -1, MAX_CHAVE + 1), "propriedades valem depois da remoção");

    raiz = inserir(raiz, 30, 5);
    CONFERE(contar(raiz) == 6 && buscar(raiz, 30)->prioridade == 70, "chave repetida não é inserida");

    liberar(raiz);
}

static void teste_remover_de_arvore_vazia_e_chave_inexistente(void) {
    CONFERE(remover(NULL, 10) == NULL, "remover de árvore vazia devolve NULL");

    No *raiz = inserir(NULL, 10, 50);
    raiz = remover(raiz, 99);
    CONFERE(contar(raiz) == 1, "remover chave que não existe não muda nada");
    raiz = remover(raiz, 10);
    CONFERE(raiz == NULL, "remover o único nó deixa a árvore vazia");
}

static void teste_aleatorio(void) {
    char presente[MAX_CHAVE] = {0};
    int total = 0;
    No *raiz = NULL;

    srand(42);
    for (int i = 0; i < OPERACOES; i++) {
        int chave = rand() % MAX_CHAVE;

        if (rand() % 3) {  // 2/3 de inserções, 1/3 de remoções
            raiz = inserir(raiz, chave, rand() % 1000);
            if (!presente[chave]) {
                presente[chave] = 1;
                total++;
            }
        } else {
            raiz = remover(raiz, chave);
            if (presente[chave]) {
                presente[chave] = 0;
                total--;
            }
        }

        if (!valida(raiz, -1, MAX_CHAVE) || contar(raiz) != total) {
            printf("FALHOU na operação %d (chave %d)\n", i, chave);
            falhas++;
            break;
        }
    }

    for (int c = 0; c < MAX_CHAVE; c++)
        CONFERE((buscar(raiz, c) != NULL) == presente[c], "busca bate com o vetor de controle");

    // com prioridades aleatórias a altura esperada é O(log n); 4 * log2(500) ≈ 36
    printf("  %d nós no fim, altura %d\n", total, altura(raiz));
    CONFERE(altura(raiz) < 40, "altura continua logarítmica");

    liberar(raiz);
}

static void teste_insercao_em_ordem_nao_degenera(void) {
    // numa BST comum, inserir 1, 2, 3, ... vira uma lista com altura n
    No *raiz = NULL;
    srand(7);
    for (int i = 1; i <= 10000; i++)
        raiz = inserir(raiz, i, rand());

    printf("  10000 chaves em ordem crescente, altura %d\n", altura(raiz));
    CONFERE(altura(raiz) < 60, "chaves em ordem não deixam a árvore virar lista");
    liberar(raiz);
}

int main(void) {
    teste_exemplo_do_readme();
    teste_remover_de_arvore_vazia_e_chave_inexistente();
    teste_aleatorio();
    teste_insercao_em_ordem_nao_degenera();

    if (falhas) {
        printf("%d teste(s) falharam\n", falhas);
        return 1;
    }
    printf("Todos os testes passaram\n");
    return 0;
}
