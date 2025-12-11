# Projeto LAEDI — Parte II: Estimativa do Formato da Pista

Este documento descreve os requisitos para a segunda parte do projeto de Laboratório de Algoritmos e Estruturas de Dados I.

## Objetivo

O objetivo desta etapa é estimar o formato geral da pista, classificando-o em uma das três categorias: **pista em curva à esquerda**, **pista em curva à direita** ou **pista em linha reta**.

Essa estimativa será baseada na análise das posições sucessivas dos pontos médios da pista, calculados a partir de $L$ linhas diferentes da imagem.

## Requisitos de Implementação

1.  **Entrada de Dados:**
    * A primeira linha contém um inteiro $L$ (número de linhas a processar).
    * Seguem $L$ blocos de dados. Cada bloco é composto por:
        * Uma linha contendo um inteiro $N$ (número de elementos/pixels da linha).
        * A linha seguinte contendo $N$ valores inteiros (pixels) separados por espaço.

2.  **Processamento:**
    * O código da Parte I poderá ser reutilizado para processar cada uma das $L$ linhas.
    * Para cada linha onde o padrão da pista for encontrado, deve-se calcular o **ponto médio** do segmento da pista (parte vermelha).
    * O ponto médio é calculado como $(p + q) / 2$, onde $p$ e $q$ são as posições de início e fim do segmento. O resultado deve ser um número inteiro (arredondado, se necessário).
    * O programa deve verificar se o padrão da pista foi encontrado em, no mínimo, **70%** do total de $L$ linhas.
    * Se a condição de 70% for atendida, o programa deve analisar a sequência dos pontos médios calculados para estimar o formato da pista (o método exato de análise fica a critério do grupo).
        * **Curva à esquerda:** Pontos médios tendem a se deslocar para a esquerda (valores menores) nas linhas sucessivas.
        * **Curva à direita:** Pontos médios tendem a se deslocar para a direita (valores maiores).
        * **Linha reta:** Pontos médios tendem a permanecer em posições próximas (pouca variação).

3.  **Saída de Dados:**
    * O programa deve imprimir **exatamente** uma das seguintes linhas, sem acentuação, com base na estimativa:
    ```
    Resultado: Curva a direita.
    ```
    * ou
    ```
    Resultado: Curva a esquerda.
    ```
    * ou
    ```
    Resultado: Pista em linha reta.
    ```
    * ou (caso menos de 70% das linhas contenham o padrão)
    ```
    Resultado: Formato da pista nao estimado.
    ```

## Outros Requisitos

* **Linguagem:** C ou C++.
* **Ambiente:** Deve ser implementado em sistema Linux.
* **Compilação:** O programa deve compilar sem erros ou avisos (warnings) com `gcc/g++`.
* **Restrições:** Não é permitido o uso de código de terceiros ou da internet. A solução deve ser implementada pelos próprios alunos.
* **Organização:** O código deve estar bem organizado, identado e conter comentários explicativos relevantes.
