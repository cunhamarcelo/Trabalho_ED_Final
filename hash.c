#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

unsigned int djb2(const char *s) {
  unsigned int h = 5381;
  while (*s) {
    h = h * 33 + (unsigned char)*s++;
  }
  return h;
}

int hashing(const char *chave, int M) {
  if (!chave || M <= 0) return 0;
  return (int)(djb2(chave) % (unsigned int)M);
}

Hash* criar_hash(int M) {
  if (M <= 0) return NULL;

  Hash *p = (Hash *)malloc(sizeof(Hash));
  if (!p) return NULL;

  p->vetor = (NoHash **)malloc((size_t)M * sizeof(NoHash *));
  if (!p->vetor) {
    free(p);
    return NULL;
  }

  for (int i = 0; i < M; i++) {
    p->vetor[i] = criar_lista();
  }
  p->M = M;
  return p;
}

void destruir_hash(Hash **p) {
  if (!p || !*p) return;

  if ((*p)->vetor) {
    for (int i = 0; i < (*p)->M; i++) {
      destruir_lista((*p)->vetor[i]);
    }
    free((*p)->vetor);
  }

  free(*p);
  *p = NULL;
}

void inserir_hash(Hash *p, const char *chave, int dado) {
  if (!p || !chave) return;
  int n = hashing(chave, p->M);
  p->vetor[n] = inserir_lista(p->vetor[n], chave, dado);
}

void remover_hash(Hash *p, const char *chave) {
  if (!p || !chave) return;
  int n = hashing(chave, p->M);
  p->vetor[n] = remover_lista(p->vetor[n], chave);
}

int buscar_hash(Hash *p, const char *chave) {
  if (!p || !chave) return -1;
  int n = hashing(chave, p->M);
  return buscar_valor(p->vetor[n], chave);
}

void imprimir_hash(Hash *p) {
  if (!p) return;
  for (int i = 0; i < p->M; i++) {
    printf("%d: ", i);
    imprimir_lista(p->vetor[i]);
  }
}