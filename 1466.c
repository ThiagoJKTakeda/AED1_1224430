/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 06/12/2026
Objetivo    : Imprimir os valores da árvore utilizando o percurso BFS.
Dificuldade : Entender o que é o percurso BFS.
Uso de IA   : Entender o BFS.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int valor;
    struct no *esquerda;
    struct no *direita;
}no;

typedef struct lista{
    no *valor;
    struct lista *proximo;
}lista;

typedef struct fila{
    lista *head;
    lista *tail;
}fila;

void inicializar_fila(fila *f){
    f->head = malloc(sizeof(lista));
    if(f->head == NULL){
        exit(1);
    }
    f->head->valor = NULL;
    f->head->proximo = NULL;
    f->tail = f->head;
}

void push_de_fila(fila *f, no *x){
    lista *novo;
    novo = (lista*)malloc(sizeof(lista));
    if(novo == NULL){
        return;
    }
    novo->valor = x;
    novo->proximo = NULL;
    f->tail->proximo = novo;
    f->tail = novo;
}

no* pop(fila *f){
    if(f->head->proximo == NULL){
        return NULL;
    }

    lista *temp = f->head->proximo;
    no *x = temp->valor;
    f->head->proximo = temp->proximo;
    if(f->head->proximo == NULL){
        f->tail = f->head;
    }
    free(temp);
    return x;
}

no* cria_no(int valor){
    no *novo = malloc(sizeof(no));
    if(novo == NULL){
        return NULL;
    }

    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

no* inserir(no *raiz, int valor){
    if(raiz == NULL){
        return cria_no(valor);
    }
    if(valor < raiz->valor){
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }
    else{
        raiz->direita = inserir(raiz->direita, valor);
    }
    return raiz;
}

void BFS(no *raiz){
    if(raiz == NULL){
        return;
    }

    fila f;
    inicializar_fila(&f);
    push_de_fila(&f, raiz);

    int primeiro = 1;

    while(f.head->proximo != NULL){
        no *atual = pop(&f);
        if(!primeiro){
            printf(" ");
        }
        printf("%d", atual->valor);
        primeiro = 0;
        if(atual->esquerda != NULL){
            push_de_fila(&f, atual->esquerda);
        }
        if(atual->direita != NULL){
            push_de_fila(&f, atual->direita);
        }
    }
    free(f.head);
}
void liberar(no *raiz){
    if(raiz!= NULL){
        liberar(raiz->esquerda);
        liberar(raiz->direita);
        free(raiz);
    }
}

int main(){
    int c = 0;
    scanf("%d", &c);
    for(int i = 0; i < c; i++){
        int n, valor;
        no* raiz = NULL;
        scanf("%d", &n);
        for(int j = 0; j < n; j++){
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }
        printf("Case %d:\n", i + 1);
        BFS(raiz);
        printf("\n\n");
        liberar(raiz);
    }
    return 0;
}
