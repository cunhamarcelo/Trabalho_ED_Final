#include <stdlib.h>
#include <stdio.h>
#include "rota.h"


// Estrutura da Lista de Prioridades

PQ* criar_fila_prioritaria(int n){
    PQ *p = (PQ*) malloc(sizeof(PQ));              
    p->valores = (elemento_lista*) malloc(n * sizeof(elemento_lista));
    p->n = 0; 
    p->tamanho = n;
    return p;
}

void destruir_fila_prioritaria(PQ **p){
    free((*p)->valores);
    free(*p);
    *p = NULL;                                     
}

int se_fila_prioritaria_vazia(PQ *p){
    return p->n == 0;
}

int se_fila_prioritaria_cheia(PQ *p){
    return p->n == p->tamanho;
}

void adicionar_verticie_lista_prioritaria(PQ *p, elemento_lista n){
    if(!se_fila_prioritaria_cheia(p)){            
        p->valores[p->n] = n;                      
        p->n++;
    }
}

static void swap(elemento_lista *a, elemento_lista *b){
    elemento_lista tmp = *a;
    *a = *b;
    *b = tmp;
}


elemento_lista retirar_verticie_menor_lista_prioritaria(PQ *p){
    int j, min = 0;
    for(j = 1; j < p->n; j++){
        if(p->valores[min].peso > p->valores[j].peso){ 
            min = j;
        }
    }                                               
    swap(&(p->valores[min]), &(p->valores[p->n-1]));
    p->n--;
    return p->valores[p->n];
}

// Bloco de Dijkstra

Caminho* dijkstra(Grafo *p, int origem, int destino){
    int quantidade_vertices = p->n;
    int *distancia = (int*) malloc(quantidade_vertices * sizeof(int));
    int *visitado  = (int*) malloc(quantidade_vertices * sizeof(int));
    int *anterior  = (int*) malloc(quantidade_vertices * sizeof(int)); 

    for (int i = 0; i < quantidade_vertices; i++) {
        distancia[i] = INF;
        visitado[i]  = 0;
        anterior[i]  = -1;
    }

    distancia[origem] = 0;

    
    PQ *fila_de_prioridade = criar_fila_prioritaria(quantidade_vertices * quantidade_vertices);

    elemento_lista inicio;
    inicio.n    = origem;
    inicio.peso = 0;
    adicionar_verticie_lista_prioritaria(fila_de_prioridade, inicio);

    while (!se_fila_prioritaria_vazia(fila_de_prioridade)) {
        elemento_lista atual = retirar_verticie_menor_lista_prioritaria(fila_de_prioridade);
        int u = atual.n;

        if (visitado[u]) continue;   
        visitado[u] = 1;

        if (u == destino) break;     

        
        No *vizinho = p->L[u];
        while (vizinho != NULL) {
            int v    = vizinho->v;
            int peso = vizinho->peso;

            if (!visitado[v] && distancia[u] != INF &&
                distancia[u] + peso < distancia[v]) {

                distancia[v] = distancia[u] + peso;
                anterior[v]  = u;

                elemento_lista proximo;
                proximo.n    = v;
                proximo.peso = distancia[v];
                adicionar_verticie_lista_prioritaria(fila_de_prioridade, proximo);
            }
            vizinho = vizinho->prox;
        }
    }

    destruir_fila_prioritaria(&fila_de_prioridade);

    
    if (distancia[destino] == INF) {
        free(distancia);
        free(visitado);
        free(anterior);
        return NULL;
    }

    
    int tamanho = 0;
    for (int v = destino; v != -1; v = anterior[v])
        tamanho++;

    Caminho *caminho = (Caminho*) malloc(sizeof(Caminho));
    caminho->vertices    = (int*) malloc(tamanho * sizeof(int));
    caminho->tamanho     = tamanho;
    caminho->peso_total  = distancia[destino];

    int idx = tamanho - 1;
    for (int v = destino; v != -1; v = anterior[v])
        caminho->vertices[idx--] = v;

    free(distancia);
    free(visitado);
    free(anterior);

    return caminho;
}

//bloco função rota
void rota(Grafo *p, int n, int x){
    Caminho *caminho = dijkstra(p,n,x);
    
    if (caminho == NULL) printf("SEM ROTA");
    else{
        int i;
        for(i = 0; i < caminho->tamanho - 1; i++){
            printf("%d -> ", caminho->vertices[i]);
        }
        printf("%d (%d km)", caminho->vertices[i], caminho->peso_total);
        free(caminho->vertices);
        free(caminho);
    };  

}