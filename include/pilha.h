#ifndef PILHA_H
#define PILHA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int id_receita;
    char nome[30];
} prato;

typedef struct pilha_no {
    prato elemento;
    struct pilha_no *prox;
} pilha_no;

typedef struct {
    pilha_no *topo;
    int tamanho;
} pilha;

void inicializa_pilha(pilha *pratos);
int push(pilha *pratos, int id_receita, const char *nome);  // retorna 1 se tudo bueno
void pop(pilha *pratos);
pilha_no* peek(pilha *pratos);   
bool pilha_vazia(pilha *pratos);
void libera_pilha(pilha *pratos);
#endif