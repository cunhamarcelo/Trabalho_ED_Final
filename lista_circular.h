#ifndef LISTA_CIRCULAR_H
#define LISTA_CIRCULAR_H

//Dados
typedef struct no_circ {
  int dado;
  struct no_circ *prox;
} NoCirc;
 
//Funções
NoCirc* criar_lista_circ();
void destruir_lista_circ(NoCirc **L);

//Imprimir
void imprimir_lista_circ(NoCirc *L);

//Adicionar
void adicionar_inicio_circ(NoCirc **L, int x);
void adicionar_final_circ(NoCirc **L, int x);

//Remover
void remover_inicio_circ(NoCirc **L);
void remover_final_circ(NoCirc **L);
void remover_valor_circ(NoCirc **L, int x);

//Buscar
int buscar_valor_circ(NoCirc *L, int x);

//Extra
int tamanho_lista_circ(NoCirc *L);
int acessar_primeiro_circ(NoCirc *L);


#endif

