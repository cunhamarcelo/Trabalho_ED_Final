#ifndef ROTA_H
#define ROTA_H

#include "grafo_lista.h"

//Bloco de Lista Prioritaria

typedef struct {
    int n;
    int peso;       
} elemento_lista;

typedef struct {
    elemento_lista *valores;  
    int tamanho, n;
} PQ;


typedef struct {
    int *vertices;   
    int tamanho;     
    int peso_total;  
} Caminho;

PQ* criar_fila_prioritaria(int n);
int se_fila_prioritaria_cheia(PQ *p);
int se_fila_prioritaria_vazia(PQ *p);
void destruir_fila_prioritaria(PQ **p);
void adicionar_verticie_lista_prioritaria(PQ *p, elemento_lista n);
elemento_lista retirar_verticie_menor_lista_prioritaria(PQ *p);  

//Bloco Dijkstra
Caminho* dijkstra(Grafo *p, int origem, int destino);  

//bloco função rota
void rota(Grafo *p, int n, int x);

#endif