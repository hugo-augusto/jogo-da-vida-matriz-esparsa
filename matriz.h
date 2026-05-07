#pragma once

// Estrutura para representar uma célula da matriz esparsa
typedef struct Celula
{
    int linha;  // Linha da célula na matriz
    int coluna; // Coluna da célula na matriz
    struct Celula *direita;
    struct Celula *baixo;
} Celula;

// Estrutura para representar a matriz esparsa
typedef struct
{
    int n;          // Dimensão da matriz (n x n)
    Celula *cabeca; // Cabeça da lista encadeada que representa a matriz
} MatrizEsparsa;

// Função para alocar memória para uma matriz esparsa com dimensão n x n
MatrizEsparsa *alocarMatrizEsparsa(int n); // Aloca e inicializa uma matriz esparsa de dimensão n x n

// Função para desalocar a memória usada por uma matriz esparsa
void desalocarMatrizEsparsa(MatrizEsparsa **matriz); // Libera a memória de uma matriz esparsa

// Função para adicionar um elemento à matriz esparsa
void adicionarElemento(MatrizEsparsa *matriz, int linha, int coluna); // Adiciona um elemento na posição especificada

// Função para buscar uma célula na matriz esparsa
Celula *buscarCelula(MatrizEsparsa *matriz, int linha, int coluna); // Busca uma célula na posição especificada
