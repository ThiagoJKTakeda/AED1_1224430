/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 07/12/2026
Objetivo    : Menor custo total de pedágio para chegar ao destino respeitando uma rota obrigatória.
Dificuldade : Aplicar o Dijkstra.
Uso de IA   : Entender e aplicar o Dijkstra.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>


typedef struct no{
    int vertice;
    int peso;
    struct no *proximo;
}no;

typedef struct grafo{
    no *lista[250];
    int quantidade;
}grafo;

void inicializar_grafo(grafo *g, int quantidade){
    g->quantidade = quantidade;

    for(int i = 0; i < quantidade; i++){
        g->lista[i] = NULL;
    }
}

void adicionar_aresta(grafo *g, int origem, int destino, int peso){
    no *novo = malloc(sizeof(no));

    novo->vertice = destino;
    novo->peso = peso;
    novo->proximo = g->lista[origem];
    g->lista[origem] = novo;

    novo = malloc(sizeof(no));
    novo->vertice = origem;
    novo->peso = peso;
    novo->proximo = g->lista[destino];

    g->lista[destino] = novo;
}

void dijkstra(grafo *g, int origem, int distancia[], int c){
    int visitado[250] = {0};
    for(int i = 0; i < g->quantidade; i++){
        distancia[i] = INT_MAX;
    }

    distancia[origem] = 0;
    for(int i = 0; i < g->quantidade; i++){
        int menor = INT_MAX;
        int atual = -1;

        for(int j = 0; j < g->quantidade; j++){
            if(!visitado[j] && distancia[j] < menor){
                menor = distancia[j];
                atual = j;
            }
        }
        if(atual == -1){
            break;
        }
        visitado[atual] = 1;
        no *aux = g->lista[atual];
        while(aux != NULL){
            int vizinho = aux->vertice;
            int peso = aux->peso;
            
            if(atual < c - 1 && vizinho != atual +1){
                aux = aux->proximo;
                continue;
            }
            if(!visitado[vizinho] && distancia[atual] + peso < distancia[vizinho]){
                distancia[vizinho] = distancia[atual] + peso;
            }
            aux = aux->proximo;
        }
    }
}


int main(){
    int N, M, C, K;

    while(scanf("%d %d %d %d", &N, &M, &C, &K) == 4){
        if(N == 0 && M == 0 && C == 0 && K == 0){
            break;
        }

        grafo g;
        inicializar_grafo(&g, N);

        for(int i = 0; i < M; i++){
            int U, V, P;
            scanf("%d %d %d", &U, &V, &P);
            adicionar_aresta(&g, U, V, P);
        }
        int distancia[250];
        dijkstra(&g, K, distancia, C);
        printf("%d\n", distancia[C-1]);
    }
    return 0;
}
