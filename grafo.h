#ifndef GRAFO_H
#define GRAFO_H

#define MAX_VERTICES 50   // máximo de cidades
#define MAX_NOME     50   // tamanho máximo do nome

typedef struct Mapa Mapa;

Mapa* mapa_criar(void);
void  mapa_destruir(Mapa *m);

int mapa_adicionar_cidade(Mapa *m, const char *nome);

int mapa_adicionar_estrada(Mapa *m, int a, int b, int km);

void mapa_vizinhos(Mapa *m, int a);       
void mapa_rota(Mapa *m, int a, int b);  // ROTA (Dijkstra)
void mapa_alcance(Mapa *m, int a);      // ALCANCE (BFS)
void mapa_regioes(Mapa *m);             // REGIOES (DFS)

#endif
