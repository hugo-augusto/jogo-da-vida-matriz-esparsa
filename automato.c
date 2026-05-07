#include <stdio.h>
#include <stdlib.h>
#include "automato.h"

// Função para inicializar o autômato
Automato* inicializarAutomato(int n)
{
    Automato* automato = (Automato*)malloc(sizeof(Automato));
    if (automato == NULL)
    {
        printf("Erro de memória\n");
        return NULL;
    }

    automato->matriz = alocarMatrizEsparsa(n);
    if (automato->matriz == NULL)
    {
        free(automato);
        return NULL;
    }

    automato->n = n;
    return automato;
}

// Função para liberar a memória do autômato
void desalocarAutomato(Automato** automato)
{
    if (automato == NULL || *automato == NULL)
        return;

    desalocarMatrizEsparsa(&((*automato)->matriz));
    free(*automato);
    *automato = NULL;
}

// Função para ler o estado inicial do autômato a partir da entrada padrão
void LeituraReticulado(Automato* automato)
{
    int n = automato->n;
    int valor;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &valor);
            if (valor == 1)
            {
                adicionarElemento(automato->matriz, i, j);
            }
        }
    }
}

// Função para evoluir o estado do autômato para a geração N
void evoluirAutomato(Automato* automato, int geracoes)
{
    for (int g = 0; g < geracoes; g++)
    {
        MatrizEsparsa* novaMatriz = alocarMatrizEsparsa(automato->n);
        if (novaMatriz == NULL)
        {
            printf("Erro ao alocar memória para a nova matriz esparsa.\n");
            return;
        }

        for (int i = 0; i < automato->n; i++)
        {
            for (int j = 0; j < automato->n; j++)
            {
                int vizinhosVivos = 0;

                for (int x = -1; x <= 1; x++)
                {
                    for (int y = -1; y <= 1; y++)
                    {
                        if (x == 0 && y == 0)
                            continue;

                        int novaLinha = i + x;
                        int novaColuna = j + y;

                        if (novaLinha >= 0 && novaLinha < automato->n && novaColuna >= 0 && novaColuna < automato->n)
                        {
                            if (buscarCelula(automato->matriz, novaLinha, novaColuna) != NULL)
                                vizinhosVivos++;
                        }
                    }
                }

                Celula* celulaAtual = buscarCelula(automato->matriz, i, j);
                if (celulaAtual != NULL)
                {
                    if (vizinhosVivos == 2 || vizinhosVivos == 3)
                    {
                        adicionarElemento(novaMatriz, i, j);
                    }
                }
                else
                {
                    if (vizinhosVivos == 3)
                    {
                        adicionarElemento(novaMatriz, i, j);
                    }
                }
            }
        }

        desalocarMatrizEsparsa(&(automato->matriz));
        automato->matriz = novaMatriz;
    }
}

// Função para imprimir o estado atual do autômato na tela
void imprimeReticulado(Automato* automato)
{
    int n = automato->n;

    printf("\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (buscarCelula(automato->matriz, i, j) != NULL)
            {
                printf("1 ");
            }
            else
            {
                printf("0 ");
            }
        }
        printf("\n");
    }
    printf("\n");
}
