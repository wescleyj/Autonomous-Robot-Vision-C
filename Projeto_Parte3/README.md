# Projeto LAEDI — Parte III: Detecção de Impedimentos na Pista

Este documento descreve os requisitos para a terceira parte do projeto de Laboratório de Algoritmos e Estruturas de Dados I.

## Objetivo

O objetivo desta etapa é realizar a detecção de impedimentos (obstáculos) na imagem da pista, considerando as informações de vários perfis (linhas). O sistema deve analisar cada perfil e determinar se a pista está normal ou impedida.

## Requisitos de Implementação

1.  **Entrada de Dados:**
    * A primeira linha contém um inteiro $L$ que representa o número de perfis (linhas) a serem processados.
    * Nas linhas seguintes, para cada um dos $L$ perfis, haverá:
        * Uma linha com o valor de $N$ (número de pixels/elementos do perfil).
        * Uma linha contendo os $N$ valores inteiros dos elementos, separados por espaço em branco.

2.  **Processamento:**
    * O código da Parte II poderá ser reutilizado como base para a implementação.
    * A detecção deve identificar alterações no padrão da pista.
    * **Padrão Normal:** A sequência de cores da pista sem obstáculos é `1 3 2 3 1` (Preto, Branco, Vermelho, Branco, Preto).
    * **Padrão com Impedimento:** Quando há um obstáculo, a região da pista (cor 2) é dividida, gerando novos segmentos (exemplo: `1 3 2 3 2 3 1`).
    * O critério para detecção final deve considerar que se o padrão de obstáculo for encontrado em pelo menos um perfil, considera-se que há impedimento.
    * O algoritmo deve ser robusto para lidar com perfis que tenham falhas de iluminação ou onde a pista não aparece completa.

3.  **Saída de Dados:**
    * O programa deve imprimir na tela **exatamente** uma das frases abaixo, sem acentuação ou cedilha:
    ```text
    Resultado: Pista sem impedimento.
    ```
    * Ou:
    ```text
    Resultado: Pista com impedimento.
    ```

## Outros Requisitos

* **Linguagem:** C ou C++.
* **Ambiente:** Sistema Linux.
* **Compilação:** O código deve compilar sem erros ou *warnings* utilizando `gcc` ou `g++`.
* **Autoria:** Não é permitido o uso de código de terceiros ou retirado da internet.
* **Organização:** O código deve estar bem organizado, indentado e conter comentários explicativos.
