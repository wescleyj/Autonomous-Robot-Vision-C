/****************

LAED1 - Projeto (Parte III) - Detecção de impedimentos na pista

Alunos: Giovanni Estevam e Wescley Navarro

Data: 10/11/2025

****************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int TipoChave;

typedef struct {
    int tipo;
    int contagem;
    int inicio;
    int fim;
} TipoItem;

typedef struct TipoCelula *TipoApontador;

typedef struct TipoCelula {
    TipoItem Item;
    TipoApontador Prox;
} TipoCelula;

typedef struct {
    TipoApontador Primeiro, Ultimo;
} TipoLista;

// inserção das funções do ziviani
void FLVazia(TipoLista *Lista) {
    Lista -> Primeiro = (TipoApontador) malloc(sizeof(TipoCelula));
    Lista -> Ultimo = Lista -> Primeiro;
    Lista -> Primeiro -> Prox = NULL;
}

int Vazia(TipoLista Lista) {
    return (Lista.Primeiro == Lista.Ultimo); 
}

void Insere(TipoItem x, TipoLista *Lista) {
    Lista -> Ultimo -> Prox = (TipoApontador) malloc(sizeof(TipoCelula));
    Lista -> Ultimo = Lista -> Ultimo -> Prox;
    Lista -> Ultimo -> Item = x;
    Lista -> Ultimo -> Prox = NULL;
}

void Retira(TipoApontador p, TipoLista *Lista, TipoItem *Item) {
    TipoApontador q;
    
    if (Vazia(*Lista ) || p == NULL || p->Prox == NULL) { 
        printf ("Erro: Lista vazia ou posicao nao existe\n");
        return;
    }
    
    q = p->Prox;
    *Item = q -> Item;
    p -> Prox = q -> Prox;

    if (p -> Prox == NULL){
        Lista -> Ultimo = p;
    }

    free(q);
}

int main(){

    int n, l;
    int obstaculo_encontrado = 0;

    scanf("%d", &l);

    if (l <= 0) {return 1;}

    for (int linha = 0; linha < l; linha++)
    {
        scanf("%d", &n);

        // verifica se n eh um valor valido
        if (n <= 0) {
            return 1;
        }

        // inicialização da lista
        TipoLista listaDeSegmentos;
        FLVazia(&listaDeSegmentos);

        // faz a alocacao dinamica dos vetores dos elementos e verifica se a alocação funcioinou
        int *vetor = (int*)malloc(n * sizeof(int));
        if (vetor == NULL){
            return 1;
        }

        // le os elementos do vetor
        for(int i = 0; i < n; ++i){
            scanf("%d", &vetor[i]);
        }

        // loop para preencher os valores da matriz
        for(int i = 0; i < n; ){
            int valor_atual = vetor[i];
            int contagem = 0, inicio = i;

            // loop interno pra contar os segmentos iguais 
            while(i < n && vetor[i] == valor_atual){
                contagem++;
                i++;
            }
            int fim = i - 1;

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

            TipoItem novoSegmento;
            novoSegmento.tipo = tipo;    
            novoSegmento.contagem = contagem;
            novoSegmento.inicio = inicio;
            novoSegmento.fim = fim;
            Insere(novoSegmento, &listaDeSegmentos);
        }

        /*  
            TABELA DFA ALTERADA
            Estados 0 a 5: padrao 13231
            Estados 6 a 10: tratamento do impedimento

            colunas: 0 -> tipo 1 (preto); 1 -> tipo 2 (vermehlo); 2 -> tipo 3 (brancc)
            
            cada elemento dentro do vetor representa o próximo estado
        */ 
        int dfa[9][3] = {
            {1,0,0}, // ESTADO 0; inicio
            {1,0,2}, // ESTADO 1; encontrou preto
            {1,3,0}, // ESTADO 2; encontrou branco
            {6,0,4}, // ESTADO 3; encontrou vermelho
            {5,7,0}, // ESTADO 4; encontrou branco sem impedimento
            {5,0,0}, // ESTADO 5; encontrou preto sem impedimento (finaliza)

            {6,7,6}, // ESTADO 6; encontrou impedimento após estado 3 (vermelho)
            {6,0,8}, // ESTADO 7; encontrou vermelho após impedimento
            {9,7,0} // ESTADO 8; encontrou branco após impedimento; finaliza com impedimento se encontrar preto
        };

        // loop para percorrer os tipos e passar pelos estados do DFA
        TipoApontador Aux = listaDeSegmentos.Primeiro->Prox;
        int estado = 0;

        while(Aux != NULL){
            int tipo = Aux->Item.tipo;

            if (tipo == -1){
                estado = 0; // reseta para o estado inicial se encontrar um tipo inválido
                Aux = Aux->Prox;
                continue;
            }
            
            estado = dfa[estado][tipo - 1];
            
            // verifica se encontrou um padrão após um impedimento
            if (estado == 9) {
                obstaculo_encontrado = 1;
                break;
            }

            Aux = Aux->Prox;
        }

        // libera a memória alocada para o vetor
        free(vetor);  

        TipoItem itemVazio;
        while (!Vazia(listaDeSegmentos)) {
        	Retira(listaDeSegmentos.Primeiro, &listaDeSegmentos, &itemVazio);
        }
        free(listaDeSegmentos.Primeiro);
    }

    // saída final 
    if(obstaculo_encontrado){
        printf("Resultado: Pista com impedimento.\n");
    } else {
        printf("Resultado: Pista sem impedimento.\n");
    }

    
    return 0;
}