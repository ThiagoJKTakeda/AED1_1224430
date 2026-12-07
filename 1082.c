/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 07/12/2026
Objetivo    : Imprimir todos os componentes de um grafo não direcionado.
Dificuldade : Aplicar o DFS e com os componentes conexos.
Uso de IA   : Entender o DFS.
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdlib.h>

typedef struct no{
    int vertice;
    struct no *proximo;
}no;

typedef struct grafo{
    no *lista[26];
    int quantidade;
}grafo;

void inicializar_grafo(grafo *g, int quantidade){
    g->quantidade = quantidade;
    for(int i = 0; i < quantidade; i++){
        g->lista[i] = NULL;
    }
}

void adicionar_aresta(grafo *g, int origem, int destino){
    no *novo = malloc(sizeof(no));
    novo->vertice = destino;
    novo->proximo = g->lista[origem];
    g->lista[origem] = novo;
}

void DFS(grafo *g, int vertice, int visitado[], int componente[], int *total){
    visitado[vertice] = 1;
    componente[(*total)++] = vertice;
    no *aux = g->lista[vertice];

    while(aux != NULL){
        int vizinho = aux->vertice;
        if(visitado[vizinho] == 0){
            DFS(g, vizinho, visitado, componente, total);
        }
        aux = aux->proximo;
    }
}

void componentes_conexos(grafo *g){
    int visitado[26] = {0};
    int componentes = 0;

    for(int i = 0; i < g->quantidade; i++){
        if(visitado[i] == 0){
            int componente[26];
            int total = 0;
            componentes++;
            DFS(g, i, visitado, componente, &total);

            for(int j = 0; j < total - 1; j++){
                for(int k = j + 1; k < total; k++){
                    if(componente[j] > componente[k]){
                        int temp = componente[j];
                        componente[j] = componente[k];
                        componente[k] = temp;
                    }
                }
            }
            for(int j = 0; j < total; j++){
                printf("%c,", componente[j] + 'a');
            }
            printf("\n");
        }
    }
    printf("%d connected components\n", componentes);
}

void liberar_grafo(grafo *g){
    for(int i = 0; i < g->quantidade; i ++){
        no *aux = g->lista[i];
        while (aux != NULL){
            no *temp = aux;
            aux = aux->proximo;
            free(temp);
        }
        g->lista[i] = NULL;
    }
    g->quantidade = 0;
}

int main(){
    int c = 0;
    scanf("%d", &c);
    for(int i = 1; i <= c; i++){
        int V, E;
        scanf("%d %d", &V, &E);

        grafo g;
        inicializar_grafo(&g, V);
        for(int j = 0; j < E; j++){
            char a, b;
            scanf(" %c %c", &a, &b);

            int u = a - 'a';
            int v = b - 'a';

            adicionar_aresta(&g, u, v);
            adicionar_aresta(&g, v, u);
        }
        printf("Case #%d:\n", i);

        componentes_conexos(&g);
        printf("\n");
        liberar_grafo(&g);
    }
    return 0;
}
