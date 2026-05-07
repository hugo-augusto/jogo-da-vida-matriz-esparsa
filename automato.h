#pragma once

#include "matriz.h" // Inclua o cabeçalho onde MatrizEsparsa está definido

// Estrutura para representar o autômato
typedef struct
{
    MatrizEsparsa *matriz;
    int n;
} Automato;

// Função para inicializar o autômato
Automato* inicializarAutomato(int n);

// Função para liberar a memória do autômato
void desalocarAutomato(Automato** automato);

// Função para ler o estado inicial do autômato a partir da entrada padrão
void LeituraReticulado(Automato* automato);

// Função para evoluir o estado do autômato para a geração N
void evoluirAutomato(Automato* automato, int geracoes);

// Função para imprimir o estado atual do autômato na tela
void imprimeReticulado(Automato* automato);
