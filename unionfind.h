#ifndef UNIONFIND_H
#define UNIONFIND_H

// TAD Union-Find (conjuntos disjuntos)

// Floresta de arvores guardada em vetores, com uniao por tamanho e compressao de caminho.

typedef struct unionfind UnionFind;

// Cria n conjuntos unitarios (elementos 0 a n-1)
UnionFind *uf_criar(int n);

// Libera toda a memoria do TAD
void uf_liberar(UnionFind *uf);

// Retorna a raiz (representante) do conjunto de x, com compressao de caminho
int uf_find(UnionFind *uf, int x);

// Une os conjuntos de a e b (uniao por tamanho).
int uf_union(UnionFind *uf, int a, int b);

// Retorna 1 se a e b estao no mesmo conjunto, 0 se nao
int uf_conectados(UnionFind *uf, int a, int b);

// Quantidade atual de conjuntos (grupos).
int uf_num_grupos(UnionFind *uf);

// Quantidade de elementos
int uf_tamanho(UnionFind *uf);

// Imprime os vetores pai[] e tam[]
void uf_imprimir(UnionFind *uf);

#endif