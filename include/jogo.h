#ifndef JOGO_H
#define JOGO_H

#include "ingredientes.h"
#include "lista_dupla.h"
#include "pedidos.h"
#include "pilha.h"
#include "receitas.h"

typedef struct {
    lista_simples *estoque;
    fila pedidos;
    lista_dupla estacoes;
    jogador jogador;
    pilha bancada;

    int turno;
    int pontuacao;
    int vidas;
    int proximo_id;

    preparo prato_atual;
} jogo;

int inicializa_jogo(jogo *partida);
void finaliza_jogo(jogo *partida);
void executa_acao(jogo *partida, int opcao);

#endif
