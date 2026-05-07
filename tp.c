#include <stdio.h>
#include <stdlib.h>
#include "automato.h"

int main()
{
    int n, geracoes;

    // Lê a dimensão do tabuleiro e o número de gerações.
    scanf("%d %d", &n, &geracoes);

    // Inicializa o autômato
    Automato* automato = inicializarAutomato(n);

    // Lê o estado inicial do reticulado.
    LeituraReticulado(automato);

    // Evolui o autômato para o número especificado de gerações.
    evoluirAutomato(automato, geracoes);

    // Imprime o estado do reticulado após as gerações.
    imprimeReticulado(automato);

    // Desaloca a memória usada pelo autômato.
    desalocarAutomato(&automato);
    
    return 0;
}
