#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"
#include "grafo_lista.h"   
#include "rota.h"                  

struct Mapa {
  Grafo *g;                                 // lista de adjacência e peso de cada estrada
  char nomes[MAX_VERTICES][MAX_NOME + 1];   // indice do vertice é o nome da cidade
  int qtd;                                  // quantidade de cidades cadastradas
};

// Item é usado só pra ordenar a saída em ordem alfabética
typedef struct {
  const char *nome;
  int idx;
  int km;
} Item;

static int cmp_item(const void *x, const void *y) {
  return strcmp(((const Item *)x)->nome, ((const Item *)y)->nome);
}

Mapa* mapa_criar(void) {
  Mapa *m = (Mapa *) malloc(sizeof(Mapa));
  if (!m) return NULL; // caso o malloc falhe na alocação de memória
  m->g = criar_grafo(MAX_VERTICES); // armazena o endereço da lista no ponteiro *g (do tipo grafo)
  m->qtd = 0; // mapa inicia sem cidades
  return m;
}

void mapa_destruir(Mapa *m) {
  if (!m) return;
  destruir_grafo(m->g);
  free(m);
}

int mapa_adicionar_cidade(Mapa *m, const char *nome) {
  if (m->qtd >= MAX_VERTICES) return -1; // caso a quantidade ultrapasse 50 cidades, não adiciona a cidade
  snprintf(m->nomes[m->qtd], MAX_NOME + 1, "%s", nome); // o nome da cidade é armazenado em m->nomes
  return m->qtd++; // aumenta em 1 a quantidade de cidades cadastradas
}

int mapa_adicionar_estrada(Mapa *m, int a, int b, int km) {
  if (a < 0 || b < 0 || a >= m->qtd || b >= m->qtd) return -1;
  if (a == b || km <= 0) return -1; // Verifica se foi passada a mesma cidade duas vezes
  inserir_aresta(m->g, a, b, km); // adiciona a estrada de fato
  return 0;
}

// VIZINHOS: percorre a lista de adjacencia de a, ordena por nome, imprime "<nome> <km>"
void mapa_vizinhos(Mapa *m, int a) {
  Item v[MAX_VERTICES];
  No *q;
  int n = 0;
  for (q = m->g->L[a]; q != NULL; q = q->prox) {
    v[n].nome = m->nomes[q->v];
    v[n].idx = q->v;
    v[n].km = q->peso;
    n++;
  }
  qsort(v, n, sizeof(Item), cmp_item); // organiza em ordem alfabética
  for (int i = 0; i < n; i++)
    printf("%s %d\n", v[i].nome, v[i].km);
}


void mapa_rota(Mapa *m, int a, int b) {
  Caminho *c = dijkstra(m->g, a, b);
  int i;
  if (c == NULL) {
    printf("SEM ROTA\n");
    return;
  }
  for (i = 0; i < c->tamanho; i++) {
    printf("%s", m->nomes[c->vertices[i]]);
    if (i < c->tamanho - 1) printf(" -> ");
  }
  printf(" (%d km)\n", c->peso_total);
  free(c->vertices);
  free(c);
}


void mapa_alcance(Mapa *m, int a) {
  Item v[MAX_VERTICES];
  int n = 0, i;
  int *visitado = alcancaveis_bfs(m->g, a); // retorna uma lista com as cidades que foram visitadas (1) ou não (0)
  for (int w = 0; w < m->qtd; w++) {
    if (visitado[w] && w != a) { // as cidades são armazenadas em v[] na ordem de seus índices v (exceto a cidade pesquisada)
      v[n].nome = m->nomes[w];
      v[n].idx = w;
      v[n].km = 0;
      n++;
    }
  }
  free(visitado);
  qsort(v, n, sizeof(Item), cmp_item); // deixa v[] em ordem alfabética
  for (i = 0; i < n; i++) { // apenas separa os nomes com um espaço
    if (i > 0) printf(" ");
    printf("%s", v[i].nome);
  }
  printf("\n");
}


void mapa_regioes(Mapa *m) {
  Item v[MAX_VERTICES];
  int impressa[MAX_VERTICES];   // indexado pelo rótulo do componente
  int *comp;
  int n = 0, total = 0, num = 0;
  int i;

  for (i = 0; i < m->qtd; i++) { // copia as cidades para a lista v[] na ordem dos índices v
    v[n].nome = m->nomes[i];
    v[n].idx = i;
    v[n].km = 0;
    n++;
  }
  qsort(v, n, sizeof(Item), cmp_item); // ordena v[] em ordem alfabética

  comp = encontra_componentes(m->g); // devolve uma lista com as cidades (índices) e suas respectivas regiões (valores)
  for (i = 0; i < MAX_VERTICES; i++) impressa[i] = 0; // inicializa todos os valores com 0

  for (i = 0; i < n; i++) { // contabiliza as regiões entre as cidades cadastradas
    if (!impressa[comp[v[i].idx]]) {
      impressa[comp[v[i].idx]] = 1;
      total++; // contador de regiões
    }
  }
  for (i = 0; i < MAX_VERTICES; i++) impressa[i] = 0;

  printf("%d regioes\n", total);
  for (i = 0; i < n; i++) {
    int c = comp[v[i].idx];
    if (impressa[c]) continue; // se impressa[c] = 1, a cidade já foi impressa
    impressa[c] = 1; // significa que a cidade em questão vai ser impressa
    printf("Regiao %d:", ++num);
    for (int j = i; j < n; j++)
      if (comp[v[j].idx] == c) // imprime toda cidade de v[] com comp = c (mesma região). Como v[] ta ordenado, os nomes vão saindo em ordem alfabética
        printf(" %s", v[j].nome);
    printf("\n");
  }
  free(comp);
}
