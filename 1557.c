/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 07/12/2026
Objetivo    : preecncher matrizes de tamanho n com valores de 2^(î+j).
Dificuldade : Usar alocação dinâmica de matriz.
Uso de IA   : Correçao de erros pontuais.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
    int **matriz;
    int n;
    while(scanf("%d", &n) != EOF && n != 0){
        matriz = malloc(n *sizeof(int*));
        for(int i = 0; i < n; i++){
            matriz[i] = malloc(n* sizeof(int));
        }
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                matriz[i][j] = 1 << (i+j);
            }
        }

        int largura = 1;
        int maior = matriz[n-1][n-1];

        while(maior >= 10){
            maior /= 10;
            largura++;
        }
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                printf("%*d", largura, matriz[i][j]);
                if(j < n-1){
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");

        for(int i = 0; i < n; i++){
            free(matriz[i]);
        }
        free(matriz);
    }
    return 0;
}
