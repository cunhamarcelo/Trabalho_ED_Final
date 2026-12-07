// Pra compilar: gcc main.c grafo.c grafo_lista.c fila.c lista_circular.c hash.c lista.c rota.c -o main

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"
#include "grafo.h"

// Procura a cidade na tabela hash, não na lista de cidades. Imprime uma mensagem de erro se não existe.
static int indice_cidade(Hash *h, const char *nome) {
    int idx = buscar_hash(h, nome);
    if (idx == -1) // a cidade não existe no mapa
        printf("ERRO: cidade %s nao encontrada\n", nome);
    return idx;
}

int main(void) {
    Hash *h = criar_hash(TAM_HASH);
    Mapa *m = mapa_criar();
    if (!h || !m) { // caso exista falha na alocação de memória
        fprintf(stderr, "Erro ao alocar memoria\n");
        destruir_hash(&h);
        mapa_destruir(m);
        return 1;
    }

    char cmd[32];

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "FIM") == 0) {
            break;

        } else if (strcmp(cmd, "CIDADE") == 0) {
            char nome[MAX_CIDADE + 1];
            if (scanf("%50s", nome) == 1) {
                if (buscar_hash(h, nome) != -1) {
                    printf("ERRO: cidade %s ja cadastrada\n", nome);
                } else {
                    int idx = mapa_adicionar_cidade(m, nome);
                    if (idx == -1)
                        printf("ERRO: limite de %d cidades atingido\n", MAX_VERTICES);
                    else
                        inserir_hash(h, nome, idx);
                }
            }

        } else if (strcmp(cmd, "ESTRADA") == 0) {
            char a[MAX_CIDADE + 1], b[MAX_CIDADE + 1];
            int km;
            if (scanf("%50s %50s %d", a, b, &km) == 3) {
                int ia = indice_cidade(h, a); // consulta a hash para achar o índice da cidade
                if (ia == -1) continue; // se não achar a cidade, interrompe
                int ib = indice_cidade(h, b);
                if (ib == -1) continue;
                if (mapa_adicionar_estrada(m, ia, ib, km) == -1)
                    printf("ERRO: estrada invalida\n");
            }

        } else if (strcmp(cmd, "HASH") == 0) {
            char nome[MAX_CIDADE + 1];
            if (scanf("%50s", nome) == 1) {
                printf("> HASH %s\n", nome);
                if (indice_cidade(h, nome) != -1)
                    printf("%s -> posicao %d\n", nome, hashing(nome, h->M));
            }

        } else if (strcmp(cmd, "VIZINHOS") == 0) {
            char a[MAX_CIDADE + 1];
            if (scanf("%50s", a) == 1) {
                printf("> VIZINHOS %s\n", a);
                int ia = indice_cidade(h, a);
                if (ia != -1) mapa_vizinhos(m, ia);
            }

        } else if (strcmp(cmd, "ROTA") == 0) {
            char a[MAX_CIDADE + 1], b[MAX_CIDADE + 1];
            if (scanf("%50s %50s", a, b) == 2) {
                printf("> ROTA %s %s\n", a, b);
                int ia = indice_cidade(h, a);
                if (ia == -1) continue;
                int ib = indice_cidade(h, b);
                if (ib == -1) continue;
                mapa_rota(m, ia, ib);
            }

        } else if (strcmp(cmd, "ALCANCE") == 0) {
            char a[MAX_CIDADE + 1];
            if (scanf("%50s", a) == 1) {
                printf("> ALCANCE %s\n", a);
                int ia = indice_cidade(h, a);
                if (ia != -1) mapa_alcance(m, ia);
            }

        } else if (strcmp(cmd, "REGIOES") == 0) {
            printf("> REGIOES\n");
            mapa_regioes(m); // printa as regiões e as cidades de cada região presente no mapa
        }
    }

    destruir_hash(&h);
    mapa_destruir(m);
    return 0;
}
