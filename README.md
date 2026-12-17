# Treap - Projeto Final de Estrutura de Dados I

![CI](https://github.com/Rafael-Ramalho-code/ED1-Treap/actions/workflows/ci.yml/badge.svg)

- **Nome:** Rafael Ramalho Pessoa Albuquerque de Brito
- **Matrícula:** 20250018190
- **Algoritmo escolhido:** 13 - Treap
- **Vídeo:** https://youtu.be/_yHMhTfl0Wc

## Arquivos

- `treap.h` - interface do TAD (struct do nó e funções)
- `treap.c` - implementação (rotações, inserção, remoção, busca, impressão)
- `main.c` - menu para usar a treap
- `exemplo.txt` - entrada de exemplo
- `testes.c` - testes automatizados (feitos depois da entrega)
- `Makefile` - atalhos para compilar e testar

## Como compilar

```
gcc main.c treap.c -o treap
```

Ou, com `make`: `make treap`.

## Testes

```
make test
```

O `testes.c` roda o exemplo do README e depois 20 mil inserções e remoções aleatórias. Depois de cada operação ele confere se a árvore continua sendo árvore de busca pelas chaves e heap de máximo pelas prioridades, e compara o conteúdo com um vetor de controle. Também insere 10 mil chaves em ordem crescente, que numa árvore de busca comum viraria uma lista, e confere que a altura continua pequena (fica em torno de 30).

Os testes compilam com AddressSanitizer, então vazamento de memória ou acesso fora do lugar também faz o teste falhar.

## Como executar

```
./treap
```

No Windows: `treap.exe`. Para rodar com o arquivo de exemplo:

```
./treap < exemplo.txt
```

## Formato da entrada

O programa mostra um menu e lê números do teclado:

```
1 - Inserir
2 - Remover
3 - Buscar
4 - Inserir com prioridade
0 - Sair
```

- `1` e depois a chave: insere a chave com prioridade sorteada (0 a 99).
- `2` e depois a chave: remove a chave.
- `3` e depois a chave: busca a chave e mostra a prioridade dela.
- `4`, depois a chave e depois a prioridade: insere com a prioridade escolhida. Serve pra repetir um exemplo e conferir o resultado, já que com a opção 1 a prioridade muda a cada execução.
- `0`: sai.

As chaves e prioridades são números inteiros. Chave repetida não é inserida.

Depois de cada operação a árvore é mostrada deitada: a raiz fica na esquerda, o filho da direita aparece acima do pai e o da esquerda abaixo. Cada nó aparece como `chave (prioridade)`. A treap usa heap de máximo, ou seja, todo pai tem prioridade maior que a dos filhos.

## Exemplo

Entrada (`exemplo.txt`), uma operação por linha de comando:

```
4 20 20
4 30 70
4 40 60
4 50 90
4 60 30
4 70 80
4 80 50
3 40
3 55
2 50
4 30 5
0
```

Os números podem vir separados por espaço ou por linha, o `scanf` aceita dos dois jeitos.

Saída esperada (o menu aparece antes de cada operação e foi tirado daqui pra ficar mais fácil de ler):

```
Chave 20 inserida com prioridade 20

20 (20)

Chave 30 inserida com prioridade 70

30 (70)
        20 (20)

Chave 40 inserida com prioridade 60

        40 (60)
30 (70)
        20 (20)

Chave 50 inserida com prioridade 90

50 (90)
                40 (60)
        30 (70)
                20 (20)

Chave 60 inserida com prioridade 30

        60 (30)
50 (90)
                40 (60)
        30 (70)
                20 (20)

Chave 70 inserida com prioridade 80

        70 (80)
                60 (30)
50 (90)
                40 (60)
        30 (70)
                20 (20)

Chave 80 inserida com prioridade 50

                80 (50)
        70 (80)
                60 (30)
50 (90)
                40 (60)
        30 (70)
                20 (20)

Chave 40 encontrada (prioridade 60)

(mesma arvore)

Chave 55 nao encontrada

(mesma arvore)

Chave 50 removida

        80 (50)
70 (80)
                        60 (30)
                40 (60)
        30 (70)
                20 (20)

Chave 30 ja existe

(mesma arvore)
```

Na busca e na chave repetida o programa imprime a árvore de novo; aqui foi trocado por "(mesma arvore)" só pra encurtar.
