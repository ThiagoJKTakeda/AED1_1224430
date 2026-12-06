/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 06/12/2026
Objetivo    : Escrever a sequencia posfixa a partir da prefixa e da infixa.
Dificuldade : Entender a lógica do exercício.
Uso de IA   : Entender como a prefixa, a infixa e a posfixa eram escritas.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

void posfixa(char s1[], char s2[], int inicio1, int inicio2, int n){
    if(n <= 0){
        return;
    }
    char raiz = s1[inicio1];
    int posicao = inicio2;
    while(s2[posicao] != raiz){
        posicao++;
    }
    int esquerda = posicao - inicio2;
    int direita = n - esquerda - 1;
    posfixa(s1, s2, inicio1 + 1, inicio2, esquerda);
    posfixa(s1, s2, inicio1 + esquerda + 1, posicao + 1, direita);
    printf("%c", raiz);
}



int main(){
    int c = 0;
    scanf("%d", &c);
    for(int i = 0; i<c; i++){
        int n = 0;
        scanf("%d", &n);
        char s1[n + 1];
        char s2[n + 1];
        scanf("%s", s1);
        scanf("%s", s2);
        posfixa(s1, s2, 0, 0, n);
        printf("\n");
    }
    return 0;
}
