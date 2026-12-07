#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

NoHash* criar_lista(void) { // Obs: como essa struct é usada apenas no hash, modifiquei o nome pra NoHash pra não ter conflito
  return NULL;
}

void destruir_lista(NoHash *p) {
  if (p != NULL) {
    destruir_lista(p->prox);
    free(p);
  }
}

NoHash* inserir_lista(NoHash *p, const char *chave, int dado) {
  if (!chave) return p;

  if (buscar_valor(p, chave) != -1) {
    return p;
  }

  NoHash *novo = (NoHash *)malloc(sizeof(NoHash));
  if (!novo) return p;

  t_item x;
  snprintf(x.chave, sizeof(x.chave), "%s", chave);
  x.dado = dado;
  novo->v = x;
  novo->prox = p;
  return novo;
}

NoHash* remover_lista(NoHash *p, const char *chave) {
  if (p == NULL || !chave)
    return p;

  if (strcmp(p->v.chave, chave) == 0) {
    NoHash *proximo = p->prox;
    free(p);
    return proximo;
  }

  p->prox = remover_lista(p->prox, chave);
  return p;
}

int buscar_valor(NoHash *p, const char *chave) {
  if (!chave) return -1;

  while (p != NULL) {
    if (strcmp(p->v.chave, chave) == 0) {
      return p->v.dado;
    }
    p = p->prox;
  }
  return -1;
}

int imprimir_lista(NoHash *p) {
  while (p != NULL) {
    printf("(%s, %d)", p->v.chave, p->v.dado);
    if (p->prox != NULL) {
      printf(" -> ");
    }
    p = p->prox;
  }
  printf("\n");
  return 0;
}