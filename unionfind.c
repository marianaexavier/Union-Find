#include <stdio.h>
#include <stdlib.h>
#include "unionfind.h"

struct unionfind {
    int *pai;   // pai[i] = pai de i; a raiz aponta para si mesma
    int *tam;   // tam[r] = numero de elementos da arvore de raiz r
    int n;
    int grupos;
};

static int valido(UnionFind *uf, int x) {
    if (uf != NULL && x >= 0 && x < uf->n) return 1;
    return 0;
}

UnionFind *uf_criar(int n) {
    if (n <= 0) return NULL;
    UnionFind *uf = malloc(sizeof(UnionFind));
    if (uf == NULL) return NULL;

    uf->pai = malloc(n * sizeof(int));
    uf->tam = malloc(n * sizeof(int));
    if (uf->pai == NULL || uf->tam == NULL) {
        free(uf->pai);
        free(uf->tam);
        free(uf);
        return NULL;
    }

    // cada elemento comeca como raiz de si mesmo
    for (int i = 0; i < n; i++) {
        uf->pai[i] = i;
        uf->tam[i] = 1;
    }

    uf->n = n;
    uf->grupos = n;
    return uf;
}

void uf_liberar(UnionFind *uf) {
    if (uf == NULL) return;
    free(uf->pai);
    free(uf->tam);
    free(uf);
}

// retorna a raiz do grupo de x, aplicando compressao de caminho
int uf_find(UnionFind *uf, int x) {
    if (!valido(uf, x)) return -1;

    //a cada elemento vistidado, cada um passa a apontar para a raiz
    if (uf->pai[x] != x)
        uf->pai[x] = uf_find(uf, uf->pai[x]);

    return uf->pai[x];
}

int uf_union(UnionFind *uf, int a, int b) {
    if (!valido(uf, a) || !valido(uf, b)) return -1;

    int raizA = uf_find(uf, a);
    int raizB = uf_find(uf, b);
    if (raizA == raizB) return 0; // nada a unir pois ja estavam no mesmo grupo

    if (uf->tam[raizA] < uf->tam[raizB]) { // garante que raizA eh a maior arvore
        int t = raizA;
        raizA = raizB; 
        raizB = t;
    }

    uf->pai[raizB] = raizA; // menor arvore vira filha da maior
    uf->tam[raizA] += uf->tam[raizB];
    uf->grupos--;
    return 1;
}

// dois elementos estao no mesmo grupo se tiverem a mesma raiz
int uf_conectados(UnionFind *uf, int a, int b) {
    if (!valido(uf, a) || !valido(uf, b)) return -1;

    int raizA = uf_find(uf, a);
    int raizB = uf_find(uf, b);

    if (raizA == raizB) return 1;

    return 0;
}

int uf_num_grupos(UnionFind *uf) {
    return uf == NULL ? 0 : uf->grupos;
}

int uf_tamanho(UnionFind *uf) {
    return uf == NULL ? 0 : uf->n;
}

void uf_imprimir(UnionFind *uf) {
    if (uf == NULL) return;
    printf("    elem: ");
    for (int i = 0; i < uf->n; i++) printf("%3d", i);

    printf("\n    pai : ");
    for (int i = 0; i < uf->n; i++) printf("%3d", uf->pai[i]);

    printf("\n    tam : ");
    for (int i = 0; i < uf->n; i++) printf("%3d", uf->tam[i]);

    printf("\n");
}