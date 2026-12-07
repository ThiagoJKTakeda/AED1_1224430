/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 07/12/2026
Objetivo    : Calcular quantos movimentos são necessários para, a partir de um grafo, formar um labirinto..
Dificuldade : Aplicar o DFS.
Uso de IA   : Entender o DFS.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include<stdlib.h>

typedef struct no{
    int vertice;
    struct no *proximo;
}no;

typedef struct grafo{
    no *lista[50]; 
    int quantidade;
}grafo;

void inicializar_grafo(grafo *g, int quantidade){
    g->quantidade = quantidade;

    for(int i = 0; i < quantidade; i++){
        g->lista[i] = NULL;
    }
}

void adicionar_arestas(grafo *g, int origem, int destino){
    no *novo = malloc(sizeof(no));
    novo->vertice = destino;
    novo->proximo = g->lista[origem];
    g->lista[origem] = novo;

    novo = malloc(sizeof(no));
    novo->vertice = origem;
    novo->proximo = g->lista[destino];
    g->lista[destino] = novo;
}


void DFS(grafo *g, int vertice, int visitado[], int *movimento){
    visitado[vertice] = 1;
    no *atual = g->lista[vertice];
    while(atual != NULL){
        int vizinho = atual->vertice;
        if(visitado[vizinho] == 0){
            (*movimento)++;
            DFS(g, vizinho, visitado, movimento);
            (*movimento)++;
        }
        atual = atual->proximo;
    }
}

void liberar_grafo(grafo *g){
    for(int i = 0; i < g->quantidade; i++){
        no *aux = g->lista[i];
        while(aux != NULL){
            no *temp = aux;
            aux = aux->proximo;
            free(temp);
        }
        g->lista[i] = NULL;
    }
    g->quantidade = 0;
}

int main(){
    int T = 0;
    scanf("%d", &T);
    for(int i = 0; i < T; i++){
        int visitado[50] = {0};
        int movimento = 0;
        int N, V, A;
        scanf("%d", &N);
        scanf("%d %d", &V, &A);

        grafo g;
        inicializar_grafo(&g, V);
        for(int j = 0; j < A; j++){
            int a, b;
            scanf("%d %d", &a, &b);

            adicionar_arestas(&g,a, b);
        }
        DFS(&g, N, visitado, &movimento);
        printf("%d\n", movimento);
        liberar_grafo(&g);
    }
    return 0;
}
