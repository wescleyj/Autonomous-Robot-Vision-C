# Projeto LAEDI — Parte I: Busca por Padrão em Sequência

Este documento descreve os requisitos para a primeira parte do projeto de Laboratório de Algoritmos e Estruturas de Dados I.

## Objetivo

O objetivo desta etapa é implementar um algoritmo de busca por padrão para identificar uma sequência específica de cores em uma linha de imagem simulada de uma pista.

O programa deve processar uma linha de valores de pixels e determinar se o padrão de "pista completa" está presente.

## O Padrão

O padrão de "pista completa" representa a sequência de cores: **preto, branco, vermelho, branco, preto**.

Utilizando o mapeamento fixo fornecido:
* Preto (0) -> **1**
* Vermelho (128) -> **2**
* Branco (255) -> **3**

O padrão de tipos de segmento a ser encontrado é a sub-sequência: **`13231`**.

## Requisitos de Implementação

1.  **Entrada de Dados:**
    * A primeira linha contém um inteiro `N` (número de elementos).
    * A segunda linha contém `N` valores inteiros (pixels) separados por espaço.

2.  **Processamento:**
    * O programa deve primeiro converter a sequência de `N` valores de entrada em uma sequência de *tipos* de segmento (ex: 1, 3, 2, 3, 1...).
    * Uma lista deve ser usada para armazenar as informações de cada segmento.
    * O programa deve então verificar se a sub-sequência `13231` existe nessa lista de tipos.

3.  **Algoritmo Obrigatório:**
    * A busca pelo padrão `13231` deve ser implementada usando obrigatoriamente o algoritmo de **Autômato Finito (DFA)** ou **Knuth-Morris-Pratt (KMP)**.
    * É sugerida a construção de uma tabela DFA para o alfabeto $\Sigma=\{1,2,3\}$.

4.  **Saída de Dados:**
    * O programa deve imprimir **exatamente** uma das seguintes linhas, sem acentuação:
    ```
    Resultado: Padrao encontrado.
    ```
    * ou
    ```
    Resultado: Padrao nao encontrado.
    ```

## Outros Requisitos

* **Linguagem:** C ou C++.
* **Ambiente:** Deve ser implementado em sistema Linux.
* **Compilação:** O programa deve compilar sem erros ou avisos (warnings) com `gcc/g++`.
* **Restrições:** Não é permitido o uso de código de terceiros ou da internet.
* **Organização:** O código deve estar bem organizado, identado e conter comentários explicativos.
