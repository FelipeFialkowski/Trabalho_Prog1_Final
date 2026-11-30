#ifndef LISTA_DUPLA_H
#define LISTA_DUPLA_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Representa cada estação
typedef struct lista_dupla_no{
    int id;
    char nome[50];
    struct lista_dupla_no *prox;
    struct lista_dupla_no *ant;

}lista_dupla_no;

// Representa a lista de estações
typedef struct {
    lista_dupla_no *inicio;
    lista_dupla_no *fim;
    int tamanho;

}lista_dupla;

typedef struct jogador{
    lista_dupla_no *estacao_atual;

}jogador;

// Funções para a lista dupla
void cria_lista_dupla(lista_dupla *lista, jogador *j);
void insere_inicio(lista_dupla *lista, int id, const char *nome);
void insere_fim(lista_dupla *lista, int id, const char *nome);
void insere_meio(lista_dupla *lista, int id, int id_nova, const char *nome);
void remove_estacao(lista_dupla *lista, int id);
lista_dupla_no* localiza_estacao(lista_dupla *lista, int id);
bool avancar(jogador *j);
bool voltar(jogador *j);

#endif