/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Thiago Jun Kimura Takeda
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1095
Data        : 15/11/2026
Objetivo    : Fazer uma sequência de acordo com o exemplo do exercício.
Dificuldade : 
Uso de IA   : 
-------------------------------------------------------------------------- */
#include <stdio.h>
 
int main() {
    int i = 1;
    for(int j = 60; j >= 0; j = j - 5){
        printf("I=%d J=%d\n", i, j);
        i = i + 3;
    }
 
    return 0;
}
