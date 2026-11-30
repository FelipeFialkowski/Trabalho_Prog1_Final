#ifndef JOGO_H
#define JOGO_H

#include "ingredientes.h"
#include "lista_dupla.h"
#include "pedidos.h"
#include "receitas.h"
#include "pilha.h"

typedef struct {
    
    lista_simples *estoque;
    fila pedidos;
    lista_dupla estacoes;
    jogador j;
    int turno;
    int pontuacao;
    int vidas;
    int proximo_id;
    preparo prato_atual;
    pilha bancada;

} variaveis;

void ver_pedidos(variaveis *jogo);
void ver_estoque(variaveis *jogo);
void avancar_estacao(variaveis *jogo);
void voltar_estacao(variaveis *jogo);
void separ_ingredientes(variaveis *jogo);
void cortar(variaveis *jogo);
void cozinhar(variaveis *jogo);
void montar(variaveis *jogo);
void entregar_pedido(variaveis *jogo);
void passar_turno_voluntariamente(variaveis *jogo);
void inicializa_jogo(variaveis *jogo);

#endif