/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 07/12/2026
Objetivo    : Realizar comandos de entrada em uma árvore binária.
Dificuldade : Aplicar todas as funções.
Uso de IA   : Corrigir erros pontuais.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no{
    int valor;
    struct no *esquerda;
    struct no *direita;
}no;

no *criar(int valor){
    no *novo = malloc(sizeof(no));
    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

no *inserir(no *raiz, int valor){
    if(raiz == NULL){
        return criar(valor);
    }
    if(valor < raiz->valor){
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }
    else if(raiz->valor < valor){
        raiz->direita = inserir(raiz->direita, valor);
    }
    return raiz;
}

no *buscar(no *raiz, int valor){
    if(raiz == NULL){
        return NULL;
    }
    if(raiz->valor == valor){
        return raiz;
    }
    if(valor < raiz->valor){
        return buscar(raiz->esquerda, valor);
    }
    else{
        return buscar(raiz->direita, valor);
    }
}

void infixo(no *raiz, int *primeiro){
    if(raiz != NULL){
        infixo(raiz->esquerda, primeiro);
        if(!(*primeiro)){
            printf(" ");
        }
        printf("%d", raiz->valor);
        *primeiro = 0;
        infixo(raiz->direita, primeiro);
    }
}

void prefixo(no *raiz, int *primeiro){
    if(raiz != NULL){
        if(!(*primeiro)){
            printf(" ");
        }
        printf("%d", raiz->valor);
        *primeiro = 0;
        prefixo(raiz->esquerda, primeiro);
        prefixo(raiz->direita, primeiro);
    }
}

void posfixo(no *raiz, int *primeiro){
    if(raiz != NULL){
        posfixo(raiz->esquerda, primeiro);
        posfixo(raiz->direita, primeiro);
        if(!(*primeiro)){
            printf(" ");
        }
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
}

no *menor(no *raiz){
    if(raiz == NULL){
        return NULL;
    }
    while(raiz->esquerda != NULL){
        raiz = raiz->esquerda;
    }
    return raiz;
}

no *maior(no *raiz){
    if(raiz == NULL){
        return NULL;
    }

    while(raiz->direita != NULL){
        raiz = raiz->direita;
    }

    return raiz;
}

no *remover(no *raiz, int valor){
    if(raiz == NULL){
        return NULL;
    }
    if(valor < raiz->valor){
        raiz->esquerda = remover(raiz->esquerda, valor);
    }
    else if(valor > raiz->valor){
        raiz->direita = remover(raiz->direita, valor);
    }
    else{
        if(raiz->esquerda == NULL){
            no *temp = raiz->direita;
            free(raiz);
            return temp;
        }
        else if(raiz->direita == NULL){
            no *temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        no *temp = maior(raiz->esquerda);
        raiz->valor = temp->valor;
        raiz->esquerda = remover(raiz->esquerda, temp->valor);
    }
    return raiz;
}

int main(){
    char comando[10];
    int valor;
    no *raiz = NULL;
    while(scanf("%s", comando) != EOF){
        if(strcmp(comando, "I") == 0){
            scanf(" %d", &valor);
            raiz =  inserir(raiz, valor);
        }
        else if(strcmp(comando, "P") == 0){
            scanf(" %d", &valor);
            no *resultado = buscar(raiz, valor);
            if(resultado == NULL){
                printf("%d nao existe\n", valor);
            }
            else{
                printf("%d existe\n", valor);
            }
        }
        else if(strcmp(comando, "INFIXA") == 0){
            int primeiro = 1;
            infixo(raiz, &primeiro);
            printf("\n");
        }
        else if(strcmp(comando, "PREFIXA") == 0){
            int primeiro = 1;
            prefixo(raiz, &primeiro);
            printf("\n");
        }
        else if(strcmp(comando, "POSFIXA") == 0){
            int primeiro = 1;
            posfixo(raiz, &primeiro);
            printf("\n");
        }
        else if(strcmp(comando, "R") == 0){
            scanf("%d", &valor);
            raiz = remover(raiz, valor);
        }
    }
    return 0;
}
