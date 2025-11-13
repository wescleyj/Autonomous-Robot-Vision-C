/****************

LAED1 - Projeto (Parte I) - Busca por padrão em sequência

Alunos: Giovanni Estevam e Wescley Navarro

Data: 12/11/2025

****************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(){

    int n, encontrado = 0, estado = 0;
    scanf("%d", &n);

    // verifica se n eh um valor valido
    if (n <= 0) {
        return 1;
    }

    // faz a alocacao dinamica dos vetores dos elementos e verifica se a alocação funcioinou
    int *vetor = (int*)malloc(n * sizeof(int));
    if (vetor == NULL){
        return 1;
    }

    // le os elementos do vetor
    for(int i = 0; i < n; ++i){
        scanf("%d", &vetor[i]);
    }

    // cria matriz alocada dinamicamente e verifica se a alocação funcionou
    int **matriz = (int**)malloc(2 * sizeof(int*));
    if(matriz == NULL){ return 1;}

     /* 
        matriz[0] contem os tipos 
        matriz[1] contem as quantidades dos segmentos
    */
    matriz[0] = NULL;
    matriz[1] = NULL;

    // k armazena a quantidade de tipos encontrados; capacidade armazena o tamanho total da matriz;
    int k = 0, capacidade = 0;

    // loop para preencher os valores da matriz
    for(int i = 0; i < n; ){
        int valor_atual = vetor[i];
        int contagem = 0;

        // loop interno pra contar os segmentos iguais 
        while(i < n && vetor[i] == valor_atual){
            contagem++;
            i++;
        }

        // encontrar o tipo depois de contar os segmentos 
        int tipo;

        switch(valor_atual){
            case 0: // preto
                tipo = 1;
                break;
            case 128: // vermelho
                tipo = 2;
                break;
            case 255: // branco
                tipo = 3;
                break;
            default: // cor nao fornecida
                tipo = -1;
                break;
        }

        // aumenta os valores da matriz se necessario
        if(k == capacidade){
            capacidade = (capacidade == 0) ? 20 : capacidade * 2;

            // aumenta as colunas da primeira linha (tipos)
            int *temp0 = (int*)realloc(matriz[0], capacidade * sizeof(int));
            if(temp0 == NULL){
                return 1;
            }
            matriz[0] = temp0;

            // aumenta as colunas da segunda linha (contagens)
            int *temp1 = (int*)realloc(matriz[1], capacidade * sizeof(int));
            if(temp1 == NULL){
                return 1;
            }
            matriz[1] = temp1;
        }

        // armazena os dados na matriz 
        matriz[0][k] = tipo;
        matriz[1][k] = contagem;
        k++;
    }

    /*  
        construção da tabela DFA para o alfabeto {1, 2, 3} e padrão 13231
        5 estados (linhas) e 3 entradas (colunas)

        linha 0 -> estado 0; e assim por diante
        coluna 0 -> tipo 1; coluna 1 -> tipo 2; coluna 2 -> tipo 3
        
        cada elemento dentro do vetor representa o próximo estado
    */ 
    int dfa[5][3] = {
        {1,0,0}, // ESTADO 0; se encontrar tipo 1 (coluna 0), vai pro estado 1
        {1,0,2}, // ESTADO 1; se encontrar tipo 3, vai pro estado 2; se encontrar tipo 1, permanece nesse estado; se encontrar tipo 2, retorna para o estado 0
        {1,3,0}, // ESTADO 2; avança se encontrar tipo 2
        {1,0,4}, // ESTADO 3; avança se encontrar tipo 3
        {5,0,0} // ESTADO 4; avança de encontrar tipo 1 
    };

    // loop para percorrer os tipos e passar pelos estados do DFA
    for (int i = 0; i < k; i++) {
        int tipo = matriz[0][i];

        if (tipo == -1)
        {
            estado = 0; // reseta para o estado inicial se encontrar um tipo inválido
            continue;
        }
        
        estado = dfa[estado][tipo - 1];
        
        // verifica se chegou ao estado final
        if (estado == 5) {
            encontrado = 1;
            break;
        }
    }
    
    // imprime o resultado
    if (encontrado) {
        printf("Resultado: Padrao encontrado.\n");
    } else {
        printf("Resultado: Padrao nao encontrado.\n");
    }

    // limpa a mempria
    free(vetor);
    free(matriz[0]);
    free(matriz[1]);
    free(matriz);

    return 0;
}