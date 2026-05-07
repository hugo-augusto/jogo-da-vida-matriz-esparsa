# 🧬 Jogo da Vida de Conway — Autômato Celular com Matriz Esparsa

Trabalho Prático 2 da disciplina **Estruturas de Dados 1**

---

## 📋 Descrição

Implementação do [Jogo da Vida de Conway](https://pt.wikipedia.org/wiki/Jogo_da_vida) em linguagem C utilizando **matrizes esparsas** com listas encadeadas. O programa simula um autômato celular em uma grade bidimensional n×n, onde cada célula pode estar **viva** (`1`) ou **morta** (`0`), evoluindo ao longo de gerações conforme as regras clássicas do jogo.

A representação esparsa armazena **apenas as células vivas**, economizando memória em reticulados com poucos elementos ativos.

### Regras do Jogo da Vida

- Uma célula **viva** com 2 ou 3 vizinhos vivos **sobrevive**
- Uma célula **viva** com menos de 2 ou mais de 3 vizinhos vivos **morre**
- Uma célula **morta** com exatamente 3 vizinhos vivos **nasce**

---

## 📁 Estrutura do Projeto

```
.
├── tp.c                # Arquivo principal (main)
├── automato.h          # Declarações do TAD Automato
├── automato.c          # Implementação do TAD Automato
├── matriz.h            # Declarações do TAD MatrizEsparsa
├── matriz.c            # Implementação do TAD MatrizEsparsa
├── Makefile            # Script de compilação
├── corretor.py         # Script de correção automática por casos de teste
├── docs/
│   ├── Relatorio.pdf   # Relatório do trabalho
│   └── ...
└── tests/              # Casos de teste (.in / .out)
```

---

## ⚙️ Compilação e Execução

### Usando o Makefile (recomendado)

```bash
make
```

### Manualmente (diretivas oficiais)

```bash
gcc -c matriz.c -Wall
gcc -c automato.c -Wall
gcc -c tp.c -Wall
gcc matriz.o automato.o tp.o -o exe
```

### Executando com arquivo de entrada

```bash
./exe < arquivo_de_teste.in
```

O programa lê da **entrada padrão** no seguinte formato:

```
<n> <geracoes>
<estado inicial do reticulado n×n com 0s e 1s>
```

**Exemplo:**

```
5 5
0 0 0 0 0
0 0 0 0 0
0 1 1 1 0
0 0 1 0 0
0 0 0 0 0
```

**Saída esperada:**

```
0 0 1 0 0
0 1 0 1 0
1 0 0 0 1
0 1 0 1 0
0 0 1 0 0
```

### Verificação de vazamento de memória (Valgrind)

```bash
gcc -g -o exe *.c -Wall
valgrind --leak-check=full -s ./exe < caso_teste.in
```

---

## 🧪 Testes Automáticos

O script `corretor.py` roda todos os casos de teste da pasta `tests/` e calcula a nota automaticamente. Cada caso de teste é composto por um arquivo `.in` (entrada) e um `.out` (saída esperada).

```bash
python3 corretor.py
```

> ⚠️ É necessário ter uma pasta `tests/` com ao menos um par de arquivos `.in` / `.out`.

---

## 🗂️ Funções Implementadas

### TAD MatrizEsparsa (`matriz.h` / `matriz.c`)

| Função | Descrição |
|---|---|
| `alocarMatrizEsparsa(n)` | Aloca uma matriz esparsa n×n |
| `desalocarMatrizEsparsa(&matriz)` | Libera toda a memória da matriz |
| `adicionarElemento(matriz, i, j)` | Insere uma célula viva na posição (i, j) |
| `buscarCelula(matriz, i, j)` | Retorna a célula em (i, j) ou NULL se morta |

### TAD Automato (`automato.h` / `automato.c`)

| Função | Descrição |
|---|---|
| `inicializarAutomato(n)` | Aloca e inicializa o autômato para um reticulado n×n |
| `desalocarAutomato(&automato)` | Libera toda a memória do autômato |
| `LeituraReticulado(automato)` | Lê o estado inicial via entrada padrão |
| `evoluirAutomato(automato, geracoes)` | Aplica as regras do Jogo da Vida por N gerações |
| `imprimeReticulado(automato)` | Imprime o estado atual do reticulado |

---

## 📊 Análise de Desempenho

Para um reticulado de dimensão `m` com `r` células vivas:

- **Tempo:** O(m²) por geração — itera todas as posições para verificar a vizinhança
- **Espaço:** O(r) — armazena apenas as `r` células vivas na lista encadeada


---

## 👥 Autores

- Hugo Augusto Silva de Faria
- Fábio Tavares

**Professor:** Pedro Henrique Lopes Silva
