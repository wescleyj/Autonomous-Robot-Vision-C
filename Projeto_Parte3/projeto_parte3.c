/****************

LAED1 - Projeto (Parte II) - Estimativa do formato da pista

Alunos: Giovanni Estevam e Wescley Navarro

Data: 14/11/2025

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

    scanf("%d", &l);

    int *pontos_medios = (int*)malloc(l * sizeof(int));
    if (pontos_medios == NULL) {return 1;}

    if (l <= 0) {return 1;}

    for (int linha = 0; linha < l; linha++)
    {
        int encontrado = 0, estado = 0;
        int ponto_medio;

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
        TipoApontador Aux = listaDeSegmentos.Primeiro->Prox;
        while(Aux != NULL){
            int tipo = Aux->Item.tipo;

            int estado_anterior = estado;

            if (tipo == -1){
                estado = 0; // reseta para o estado inicial se encontrar um tipo inválido
                Aux = Aux->Prox;
                continue;
            }
            
            estado = dfa[estado][tipo - 1];

            if (estado == 3 && estado_anterior == 2)
            {
                ponto_medio = (Aux->Item.inicio + Aux->Item.fim) / 2;
            }
            
            // verifica se chegou ao estado final
            if (estado == 5) {
                encontrado = 1;
                break;
            }

            Aux = Aux->Prox;
        }

        // armazena o ponto médio se o padrão foi encontrado
        if (encontrado) {
            pontos_medios[linha] = ponto_medio;
        }
        else {
            pontos_medios[linha] = -100; // valor indicando que o padrão não foi encontrado
        }

        // libera a memória alocada para o vetor
        free(vetor);  

        TipoItem itemVazio;
        while (!Vazia(listaDeSegmentos)) {
        	Retira(listaDeSegmentos.Primeiro, &listaDeSegmentos, &itemVazio);
        }
        free(listaDeSegmentos.Primeiro);
    }

    int linhas_invalidas = 0;

    // faz um loop para contar as linhas invalidas
    for(int i = 0; i < l; ++i){
        if(pontos_medios[i] == -100){
            linhas_invalidas++;
        }
    }
    
    int linhas_validas = l - linhas_invalidas;

    // verifica se existe pelo menos 70% das linhas válidas
    if((double)linhas_validas/l < 0.7){
        printf("Resultado: Formato da pista nao estimado.\n");
        free(pontos_medios);
        return 0;
    }

    int aux = 0;

    // loop para pegar a linha do primeiro valor valido
    while(aux < l && pontos_medios[aux] == -100){
        aux++;
    }

    int pm_anterior = -1;

    // armazena o primeiro valor valido (se houver) em pm_anterior
    if(aux < l){
        pm_anterior = pontos_medios[aux];
    }

    // armazena o valor da soma das diferenças dos pontos médios das linhas vpalidas
    int tendencia = 0;

    // armazena a quantidade de somas feitas dentro do loop
    int somas = 0;

    // inicia o loop da posicao do último valor válido + 1
    for(int i = aux + 1; i < l; ++i){

        // pula linhas invalidas
        if(pontos_medios[i] == -100){
            continue;
        }

        // soma a diferença dos pontos médios
        tendencia += (pontos_medios[i] - pm_anterior);

        // incrementa a quantidade de somas
        somas++;

        // atualiza o valor do ponto medio anterior
        pm_anterior = pontos_medios[i];
    }

    // faz o cálculo da tendência média
    int tendencia_media = (somas != 0) ? (tendencia/somas) : 0;
    
    // se a tendencia media for maior que 2 (valor utilizado como margem), os pontos médios tendem à esquerda
    if(tendencia_media > 2){
        printf("Resultado: Curva a esquerda.\n");
    } else if(tendencia_media < -2){
        // se a tendencia media < -2, os pontos médios tendem à direita
        printf("Resultado: Curva a direita.\n");
    } else {
        // se a tendencia média estiver dentro do intervalo [-2,2], os pontos tendem a seguir uma linha reta
        printf("Resultado: Pista em linha reta.\n");
    }

    free(pontos_medios);

    return 0;
}