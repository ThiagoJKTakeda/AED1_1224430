/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 06/12/2026
Objetivo    : Escrever a sequencia posfixa a partir da prefixa e da infixa.
Dificuldade : Entender a lógica do exercício.
Uso de IA   : Entender como a prefixa, a infixa e a posfixa eram escritas.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <string.h>

void posfixa(char s1[], char s2[], int inicio1, int inicio2, int tamanho){
    if(tamanho <= 0){
        return;
    }
    char raiz = s1[inicio1];
    int posicao = inicio2;
    while(s2[posicao] != raiz){
        posicao++;
    }
    int esquerda = posicao - inicio2;
    int direita = tamanho - esquerda - 1;
    posfixa(s1, s2, inicio1 + 1, inicio2, esquerda);
    posfixa(s1, s2, inicio1 + esquerda + 1, posicao + 1, direita);
    printf("%c", raiz);
}

int main(){
    char s1[27], s2[27];
    while(scanf("%s %s", s1, s2) != EOF){
        int tamanho = strlen(s1);
        posfixa(s1, s2, 0, 0, tamanho);
        printf("\n");
    }
    return 0;
}
