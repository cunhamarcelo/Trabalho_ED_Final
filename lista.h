#ifndef LISTA_H
#define LISTA_H

#define MAX_CIDADE 50

typedef struct {
  char chave[MAX_CIDADE + 1];
  int dado;
} t_item;

typedef struct NoHash {
  t_item v;
  struct NoHash *prox;
} NoHash;

NoHash* criar_lista(void);
void destruir_lista(NoHash *p);

NoHash* inserir_lista(NoHash *p, const char *chave, int dado);
NoHash* remover_lista(NoHash *p, const char *chave);

int buscar_valor(NoHash *p, const char *chave);
int imprimir_lista(NoHash *p);

#endif