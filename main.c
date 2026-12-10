#include <stdio.h>
#include <string.h>
#include "unionfind.h"

int main(int argc, char *argv[]) {
    int mostrar_vetores = (argc > 1 && strcmp(argv[1], "-v") == 0);
    int n, m, q;

    // le numero de elementos
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Erro: numero de elementos invalido.\n");
        return 1;
    }

    UnionFind *uf = uf_criar(n); // cria n conjuntos unitarios

    if (uf == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return 1;
    }

    // le quantidade de ligacoes
    if (scanf("%d", &m) != 1 || m < 0) {
        printf("Erro: numero de ligacoes invalido.\n");
        uf_liberar(uf);
        return 1;
    }

    printf("Elementos: %d (0 a %d), grupos iniciais: %d\n\n", n, n - 1, uf_num_grupos(uf));

    for (int i = 0; i < m; i++) {
        int a, b;
        // le as ligacoes entre os elementos
        if (scanf("%d %d", &a, &b) != 2) {
            printf("Erro: ligacao %d mal formatada.\n", i + 1);
            uf_liberar(uf);
            return 1;
        }

        // une os grupos a e b
        int r = uf_union(uf, a, b);
        if (r == -1) {
            printf("Ligacao %d-%d: INVALIDA (indice fora de 0..%d)\n", a, b, n - 1);
            continue;
        }

        printf("Ligacao %d-%d: %d grupos", a, b, uf_num_grupos(uf));
        if (r == 0) printf(" (ja estavam no mesmo grupo)");
        printf("\n");
        if (mostrar_vetores) uf_imprimir(uf);
    }

    // le a quantidade de consultas
    if (scanf("%d", &q) != 1 || q < 0) {
        printf("Erro: numero de consultas invalido.\n");
        uf_liberar(uf);
        return 1;
    }

    printf("\n");

    // realiza as consultas
    for (int i = 0; i < q; i++) {
        int a, b;
        // le o par de elementos a ser consultado
        if (scanf("%d %d", &a, &b) != 2) {
            printf("Erro: consulta %d mal formatada.\n", i + 1);
            uf_liberar(uf);
            return 1;
        }

        int r = uf_conectados(uf, a, b);
        if (r == -1)
            printf("Consulta %d %d: INVALIDA (indice fora de 0..%d)\n", a, b, n - 1);
        else
            printf("Consulta %d %d: %s\n", a, b, r ? "SIM" : "NAO");
    }

    uf_liberar(uf);
    return 0;
}