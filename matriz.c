#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"

// Função para alocar memória para uma matriz esparsa de dimensão n x n
MatrizEsparsa *alocarMatrizEsparsa(int n)
{
    MatrizEsparsa *matriz = (MatrizEsparsa *)malloc(sizeof(MatrizEsparsa));
    if (matriz == NULL)
    {
        printf("Erro de memória\n");
        return NULL;
    }

    matriz->n = n;
    matriz->cabeca = NULL;

    return matriz;
}

// Função para desalocar a memória de uma matriz esparsa
void desalocarMatrizEsparsa(MatrizEsparsa **matriz)
{
    if (matriz == NULL || *matriz == NULL)
    {
        return;
    }

    Celula *linhaAtual = (*matriz)->cabeca;
    while (linhaAtual != NULL)
    {
        Celula *colunaAtual = linhaAtual;
        linhaAtual = linhaAtual->baixo;

        while (colunaAtual != NULL)
        {
            Celula *temp = colunaAtual;
            colunaAtual = colunaAtual->direita;
            free(temp);
        }
    }

    free(*matriz);
    *matriz = NULL;
}

// Função para adicionar um elemento à matriz esparsa
void adicionarElemento(MatrizEsparsa *matriz, int linha, int coluna)
{
    Celula *novaCelula = (Celula *)malloc(sizeof(Celula));
    if (novaCelula == NULL)
    {
        printf("Erro de memória\n");
        return;
    }

    novaCelula->linha = linha;
    novaCelula->coluna = coluna;
    novaCelula->direita = NULL;
    novaCelula->baixo = NULL;

    // Inserção na lista encadeada na ordem correta
    Celula **atual = &(matriz->cabeca);
    while (*atual != NULL && ((*atual)->linha < linha || ((*atual)->linha == linha && (*atual)->coluna < coluna)))
    {
        if ((*atual)->linha == linha)
        {
            atual = &((*atual)->direita);
        }
        else
        {
            atual = &((*atual)->baixo);
        }
    }

    novaCelula->direita = *atual;

    // Verificação do valor de (*atual)->linha para definir novaCelula->baixo
    if (*atual != NULL && (*atual)->linha == linha)
    {
        novaCelula->baixo = (*atual)->baixo;
    }
    else
    {
        novaCelula->baixo = NULL;
    }

    *atual = novaCelula;
}

// Função para buscar uma célula na matriz esparsa
Celula *buscarCelula(MatrizEsparsa *matriz, int linha, int coluna)
{
    Celula *atual = matriz->cabeca;
    while (atual != NULL)
    {
        if (atual->linha == linha && atual->coluna == coluna)
        {
            return atual;
        }
        if (atual->linha == linha)
        {
            atual = atual->direita;
        }
        else
        {
            atual = atual->baixo;
        }
    }
    return NULL;
}
                                               