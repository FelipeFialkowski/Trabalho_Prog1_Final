#include "pilha.h"

void inicializa_pilha(pilha *pratos){
    pratos->topo = NULL;
    pratos->tamanho = 0;
}

int push(pilha *pratos, int id_receita, const char *nome) {
    pilha_no *novo = malloc(sizeof(pilha_no));
    if (novo == NULL)
        return 0;

    novo->elemento.id_receita = id_receita;
    strncpy(novo->elemento.nome, nome, sizeof(novo->elemento.nome) - 1);
    novo->elemento.nome[sizeof(novo->elemento.nome) - 1] = '\0';

    novo->prox = pratos->topo;
    pratos->topo = novo;
    pratos->tamanho++;
    return 1;
}

void pop(pilha *pratos) {
    if (pratos->topo == NULL)
        return;

    pilha_no *aux = pratos->topo;
    pratos->topo = pratos->topo->prox;
    free(aux);
    pratos->tamanho--;
}

pilha_no* peek(pilha *pratos) {
    return pratos->topo;
}

bool pilha_vazia(pilha *pratos) {
    return pratos->topo == NULL;
}

void libera_pilha(pilha *pratos) {
    while (pratos->topo != NULL) {
        pop(pratos);
    }
}