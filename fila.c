#include "fila.h"
#include <stdlib.h>
#include <stdio.h>

Fila* fila_criar() {
  Fila *p = (Fila*) malloc(sizeof(Fila));
  p->tam = 0;
  p->L = criar_lista_circ();
return p; 
} 

void fila_destruir(Fila **p) {// p recebe &F
  destruir_lista_circ(&((*p)->L));
  free(*p);
  *p = NULL;
}

//Inserção

void fila_adicionar(Fila **p, int x) {// p recebe &F
  adicionar_final_circ(&((*p)->L), x);
  (*p)->tam++;
}

//Acessar

int fila_topo(Fila *p) {// p recebe F
  return acessar_primeiro_circ(p->L);
}

//Remoção

void fila_remover(Fila **p) {// p recebe &L
  remover_inicio_circ(&((*p)->L));
  (*p)->tam--;
}

//Tamanho

int fila_tamanho(Fila *p) {// p recebe L
  return p->tam;
}
