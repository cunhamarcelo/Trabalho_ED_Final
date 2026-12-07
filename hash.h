#ifndef HASH_H
#define HASH_H

#include "lista.h"

#define TAM_HASH 53

typedef struct {
  NoHash **vetor;
  int M;
} Hash;

unsigned int djb2(const char *s);
int hashing(const char *chave, int M);

Hash* criar_hash(int M);
void destruir_hash(Hash **p);

void inserir_hash(Hash *p, const char *chave, int dado);
void remover_hash(Hash *p, const char *chave);

int buscar_hash(Hash *p, const char *chave);
void imprimir_hash(Hash *p);

#endif