# Union-Find (Conjuntos Disjuntos)

- **Nome:** Mariana Esthefany Xavier dos Santos
- **Matrícula:** 20250019518
- **Algoritmo:** 16 - Union-Find
- **Disciplina:** Estrutura de Dados I (2026.2)
- **Professor:** Prof. Dr. Daniel Faustino Lacerda de Souza

## Sobre o projeto

Implementação em C do Union-Find (conjuntos disjuntos) como uma floresta de árvores guardada em vetores, com **união por tamanho** e **compressão de caminho**. O programa lê uma sequência de ligações entre elementos, informa quantos grupos existem após cada uma e, ao final, responde consultas do tipo "os elementos `a` e `b` estão ligados?".

O algoritmo foi implementado do zero, sem reaproveitar código do repositório `exemplosed1`.

## Estrutura dos arquivos

| Arquivo | Descrição |
|---|---|
| `unionfind.h` | Interface do TAD (declaração das funções) |
| `unionfind.c` | Implementação do TAD (`find`, `union`, etc.) |
| `main.c` | Leitura da entrada e impressão dos resultados |
| `entrada1.txt` | Exemplo principal |
| `entrada2.txt` | Exemplo de casos de borda |

## Compilar

```bash
gcc -Wall -Wextra -o uf main.c unionfind.c
```

## Executar

O programa lê da entrada padrão, então basta redirecionar um arquivo:

```bash
./uf < entrada1.txt
```

Para mostrar também os vetores `pai[]` e `tam[]` após cada ligação, use a opção `-v`:

```bash
./uf -v < entrada1.txt
```

## Formato da entrada

```
n            <- número de elementos (numerados de 0 a n-1)
m            <- número de ligações
a b          <- m linhas, cada uma com um par de elementos a ligar
...
q            <- número de consultas
a b          <- q linhas, cada uma com um par de elementos a consultar
...
```

Todos os valores são inteiros separados por espaço ou quebra de linha. Índices fora do intervalo `0..n-1` não derrubam o programa: a ligação ou consulta é marcada como `INVALIDA` e o programa continua.

## Exemplo 1 (`entrada1.txt`)

Entrada:

```
10
5
0 1
2 3
1 3
4 5
0 2
3
0 3
4 9
5 4
```

Saída esperada:

```
Elementos: 10 (0 a 9), grupos iniciais: 10

Ligacao 0-1: 9 grupos
Ligacao 2-3: 8 grupos
Ligacao 1-3: 7 grupos
Ligacao 4-5: 6 grupos
Ligacao 0-2: 6 grupos (ja estavam no mesmo grupo)

Consulta 0 3: SIM
Consulta 4 9: NAO
Consulta 5 4: SIM
```

## Exemplo 2: casos de borda (`entrada2.txt`)

Este exemplo testa situações limite: unir um elemento com ele mesmo (`0 0`), ligações com índices fora do intervalo (`1 7` e `-1 2`) e uma consulta com índice inválido (`2 9`). O esperado é que o programa trate cada caso sem quebrar.

Entrada:

```
5
4
0 0
1 7
-1 2
3 4
3
0 1
3 4
2 9
```

Saída esperada:

```
Elementos: 5 (0 a 4), grupos iniciais: 5

Ligacao 0-0: 5 grupos (ja estavam no mesmo grupo)
Ligacao 1-7: INVALIDA (indice fora de 0..4)
Ligacao -1-2: INVALIDA (indice fora de 0..4)
Ligacao 3-4: 4 grupos

Consulta 0 1: NAO
Consulta 3 4: SIM
Consulta 2 9: INVALIDA (indice fora de 0..4)
```

## Vídeo

[Union-Find (Conjuntos Disjuntos)](https://youtu.be/W-xlrc6Aosc)