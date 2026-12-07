#include <stdio.h>
#include <stdlib.h>
#include "grafo_lista.h"
#include "fila.h"


// Grafo (lista de adjacência)

Grafo* criar_grafo(int n) { // Parâmetro é o número de vértices do grafo
  Grafo *p = (Grafo *) malloc(sizeof(Grafo));
  if (!p) return NULL;
  p->n = n;
  p->L = (No **) malloc(n * sizeof(No *));
  for (int i = 0; i < n; i++)
    p->L[i] = NULL; // Os vértices ainda não possuem estradas (arestas), são apenas inicializados
  return p;
}

void destruir_grafo(Grafo *p) {
  No *q, *prox;
  if (!p) return;
  for (int i = 0; i < p->n; i++) {
    for (q = p->L[i]; q != NULL; q = prox) {
      prox = q->prox;
      free(q);
    }
  }
  free(p->L);
  free(p);
}

// Insere v na lista *cabeca, mantendo a lista ordenada por v.
static void inserir_na_lista(No **cabeca, int v, int peso) {
  No **pp = cabeca; // pp aponta para o ponteiro que guarda o nó
  while (*pp != NULL && (*pp)->v < v) // mantém a lista ordenada
    pp = &(*pp)->prox;

  if (*pp != NULL && (*pp)->v == v) {  // se a estrada já existe, apenas atualiza a distância (peso)
    (*pp)->peso = peso;
    return;
  }

  No *novo = (No *) malloc(sizeof(No));
  novo->v = v;
  novo->peso = peso;
  novo->prox = *pp;
  *pp = novo;
}

static void remover_da_lista(No **cab, int v) {
  No **pp = cab;
  while (*pp != NULL && (*pp)->v != v)
    pp = &(*pp)->prox;
  if (*pp != NULL) {
    No *aux = *pp;
    *pp = aux->prox;
    free(aux);
  }
}

void inserir_aresta(Grafo *p, int u, int v, int peso) { // liga dois vértices (cria a estrada)
  inserir_na_lista(&p->L[u], v, peso);   // u -> v
  if (u != v)
    inserir_na_lista(&p->L[v], u, peso); // v -> u (mão dupla)
    // No nosso caso, como o grafo é não direcionado, ocorrem essas duas inserções
}

void remover_aresta(Grafo *p, int u, int v) { // remove uma estrada entre duas cidades
  remover_da_lista(&p->L[u], v);
  if (u != v)
    remover_da_lista(&p->L[v], u);
}

int peso_aresta(Grafo *p, int u, int v) {
  No *q;
  for (q = p->L[u]; q != NULL && q->v <= v; q = q->prox)
    if (q->v == v) return q->peso;
  return 0;
}

int tem_aresta(Grafo *p, int u, int v) {
  return peso_aresta(p, u, v) > 0;
}

void imprimir_arestas(Grafo *p) {
  int u;
  No *q;
  for (u = 0; u < p->n; u++)
    for (q = p->L[u]; q != NULL; q = q->prox)
      if (u < q->v)                          
        printf("{%d,%d} %d\n", u, q->v, q->peso);
}

int get_vertices(Grafo *p) {
  return p->n;
}

// PERCURSOS

// DFS

static int dfs_busca(Grafo *p, int *visitado, int u, int v) {
  No *q;
  if (u == v) return 1;
  visitado[u] = 1;
  for (q = p->L[u]; q != NULL; q = q->prox)
    if (!visitado[q->v] && dfs_busca(p, visitado, q->v, v))
      return 1;
  return 0;
}

int existe_caminho(Grafo *p, int u, int v) {
  int *visitado = (int *) calloc(p->n, sizeof(int));
  int encontrou = dfs_busca(p, visitado, u, v);
  free(visitado);
  return encontrou;
}

// DFS que rotula cada vértice com o número da sua região
static void dfs_componente(Grafo *p, int *C, int comp, int u) {
  No *q;
  C[u] = comp; // rotula o número da região na cidade em questão
  for (q = p->L[u]; q != NULL; q = q->prox)
    if (C[q->v] == -1) // analisa o vizinho
      dfs_componente(p, C, comp, q->v); // empilha 
}

int* encontra_componentes(Grafo *p) {
  int *C = (int *) malloc(p->n * sizeof(int));
  int u, comp = 0;
  for (u = 0; u < p->n; u++)
    C[u] = -1; // inicia todas as posições da lista C com -1 (sem região)
  for (u = 0; u < p->n; u++) {
    if (C[u] == -1) {
      dfs_componente(p, C, comp, u); // essa função é chamada para rotular a região
      comp++; // após rotular as cidades da região, parte para uma nova região
    }
  }
  return C; // devolve a lista com as cidades que são da mesma região (mesmo valor comp) + nós que não foram preenchidos (-1)
}


static void dfs_arvore(Grafo *p, int *pai, int u, int v) {
  No *q;
  pai[v] = u;
  for (q = p->L[v]; q != NULL; q = q->prox)
    if (pai[q->v] == -1)
      dfs_arvore(p, pai, v, q->v);
}

int* encontra_caminhos(Grafo *p, int u) {
  int i, *pai = (int *) malloc(p->n * sizeof(int));
  for (i = 0; i < p->n; i++) pai[i] = -1;
  dfs_arvore(p, pai, u, u);
  return pai;
}

void imprimir_caminho_reverso(int *pai, int v) {
  printf("%d ", v);
  if (pai[v] != v)
    imprimir_caminho_reverso(pai, pai[v]);
}

void imprimir_caminho(int *pai, int v) {
  if (pai[v] != v)
    imprimir_caminho(pai, pai[v]);
  printf("%d ", v);
}

// BFS

// algoritmo da busca em largura
int* alcancaveis_bfs(Grafo *p, int u) {
  int *visitado = (int *) calloc(p->n, sizeof(int));
  Fila *F = fila_criar();
  No *q;
  int i;
  fila_adicionar(&F, u);
  visitado[u] = 1; // já marca a cidade pesquisada como visitada
  while (fila_tamanho(F) > 0) {
    i = fila_topo(F);
    fila_remover(&F); // remove o primeiro da fila
    for (q = p->L[i]; q != NULL; q = q->prox) {
      if (!visitado[q->v]) { // Se q->v é 1, sabe-se que esse vizinho já foi visitado
        visitado[q->v] = 1; // marca o vizinho ao entrar na fila, pra evitar repetição
        fila_adicionar(&F, q->v); // adiciona o índice v (do vizinho) no fim da fila
      }
    }
  }
  fila_destruir(&F);
  return visitado; // retorna uma lista, em que o valor correspondente ao índice (cidade) indica se foi visitado (1) ou não (0)
}

int existe_caminho_v2(Grafo *p, int u, int v) {
  int *visitado = alcancaveis_bfs(p, u);
  int encontrou = visitado[v];
  free(visitado);
  return encontrou;
}
