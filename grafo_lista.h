#ifndef GRAFO_LISTA_H
#define GRAFO_LISTA_H

#define INF 1000000000   // maior que qualquer distancia possivel (50 cidades)

// Nó da lista de adjacência (cidade)
typedef struct no {
  int v;              // vértice na outra ponta da estrada (vulgo vizinho)
  int peso;           // distância em km (> 0)
  struct no *prox;
} No;

typedef struct {
  No **L;           // L[u] = lista de adjacencia do vertice u (ordenada por v)
  int n;            // quantidade de vértices
} Grafo;

// grafo
Grafo* criar_grafo(int n);
void destruir_grafo(Grafo *p);

void inserir_aresta(Grafo *p, int u, int v, int peso);  
void remover_aresta(Grafo *p, int u, int v);

int tem_aresta(Grafo *p, int u, int v);    
int peso_aresta(Grafo *p, int u, int v);    
void imprimir_arestas(Grafo *p);
int get_vertices(Grafo *p);

// percursos
int existe_caminho(Grafo *p, int u, int v);     
int existe_caminho_v2(Grafo *p, int u, int v);  
int* alcancaveis_bfs(Grafo *p, int u);        
int* encontra_componentes(Grafo *p);            
int* encontra_caminhos(Grafo *p, int u);        
void imprimir_caminho_reverso(int *pai, int v);
void imprimir_caminho(int *pai, int v);

#endif
