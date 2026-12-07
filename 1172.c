/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 07/12/2026
Objetivo    : Ler um vetor e trcoar os valores nulos ou negativos por 1.
Dificuldade : 
Uso de IA   : Corrigir um erro pontual.
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdlib.h>

int main(){
    int *v;
    v = malloc(10 *sizeof(int));

    for(int i = 0; i < 10; i++){
        scanf("%d", (v+i));
    }
    for(int i = 0; i < 10; i++){
        if(*(v+i) <= 0){
            *(v+i) = 1;
        }
    }
    for(int i = 0; i < 10; i++){
        printf("X[%d] = %d\n", i, *(v+i));
    }
    
    return 0;
}
