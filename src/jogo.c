#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "jogo.h"

/*
 * Retorno:
 *  1: inteiro lido corretamente
 *  0: fim da entrada (EOF)
 * -1: entrada invalida ou numero fora do intervalo de int
 */
static int ler_inteiro(int *valor)
{
    char entrada[50];
    char *fim;

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        return 0;

    errno = 0;
    long numero = strtol(entrada, &fim, 10);

    if (fim == entrada || errno == ERANGE ||
        (*fim != '\n' && *fim != '\0') ||
        numero < INT_MIN || numero > INT_MAX) {
        return -1;
    }

    *valor = (int) numero;
    return 1;
}

static void avancar_estacao(jogo *partida)
{
    if (!avancar(&partida->jogador)) {
        printf("Não é possível avançar de estação\n");
        return;
    }

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void voltar_estacao(jogo *partida)
{
    if (!voltar(&partida->jogador)) {
        printf("Não é possível voltar de estação\n");
        return;
    }

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void consultar_estoque(jogo *partida)
{
    if (partida->jogador.estacao_atual == NULL ||
        partida->jogador.estacao_atual->id != 1) {
        printf("\nNão é possível ver o estoque fora do estoque\n");
        return;
    }

    imprime_lista(partida->estoque);
}

static void pegar_ingredientes(jogo *partida)
{
    if (partida->jogador.estacao_atual == NULL ||
        partida->jogador.estacao_atual->id != 1) {
        printf("Não é possível pegar ingredientes fora do estoque\n");
        return;
    }

    if (partida->prato_atual.ativo) {
        printf("Já há um prato sendo feito\n");
        return;
    }

    printf("\nReceitas disponíveis:\n");

    for (int i = 0; i < QTD_RECEITAS; i++) {
        printf("[%d] %s\n", receitas[i].id, receitas[i].nome);

        for (int k = 0; k < receitas[i].qtd_ingredientes; k++) {
            printf("    - id %d : %d unidade(s)\n",
                   receitas[i].ingredientes[k].id_ingrediente,
                   receitas[i].ingredientes[k].quantidade);
        }
    }

    printf("[0] Cancelar\n");
    printf("Escolha o ID da receita: ");

    int id_receita;
    int leitura = ler_inteiro(&id_receita);

    if (leitura == 0)
        return;

    if (leitura < 0) {
        printf("Entrada inválida.\n");
        return;
    }

    if (id_receita == 0) {
        printf("Operação cancelada.\n");
        return;
    }

    receita *r = busca_receita(id_receita);

    if (r == NULL) {
        printf("Receita não encontrada.\n");
        return;
    }

    /* Primeiro verifica todos os ingredientes, sem consumir nenhum. */
    for (int i = 0; i < r->qtd_ingredientes; i++) {
        int id_ing = r->ingredientes[i].id_ingrediente;
        int qtd_nec = r->ingredientes[i].quantidade;

        if (!tem_quantidade_suficiente(partida->estoque, id_ing, qtd_nec)) {
            printf("Falta o ingrediente de id %d (precisa de %d)\n",
                   id_ing, qtd_nec);
            printf("Não foi possível iniciar o preparo. Ingredientes insuficientes.\n");
            return;
        }
    }

    /* Só consome depois de confirmar que há todos os ingredientes. */
    for (int i = 0; i < r->qtd_ingredientes; i++) {
        int id_ing = r->ingredientes[i].id_ingrediente;
        int qtd_nec = r->ingredientes[i].quantidade;

        if (!consome_ingrediente(partida->estoque, id_ing, qtd_nec)) {
            printf("Erro ao consumir ingredientes.\n");
            return;
        }
    }

    partida->prato_atual.ativo = 1;
    partida->prato_atual.id_receita = r->id;
    partida->prato_atual.ingrediente_separado = 1;
    partida->prato_atual.corte = 0;
    partida->prato_atual.cozinhar = 0;

    printf("Ingredientes separados com sucesso para: %s\n", r->nome);

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void cortar_ingredientes(jogo *partida)
{
    if (partida->jogador.estacao_atual == NULL ||
        partida->jogador.estacao_atual->id != 2) {
        printf("Não é possível cortar fora da tábua\n");
        return;
    }

    if (!partida->prato_atual.ativo) {
        printf("Selecione uma receita antes de cortar os ingredientes\n");
        return;
    }

    if (!partida->prato_atual.ingrediente_separado) {
        printf("Separe os ingredientes antes de cortá-los\n");
        return;
    }

    if (partida->prato_atual.corte) {
        printf("Ingredientes já cortados\n");
        return;
    }

    partida->prato_atual.corte = 1;
    printf("Ingredientes cortados com sucesso\n");

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void esquentar_ingredientes(jogo *partida)
{
    if (partida->jogador.estacao_atual == NULL ||
        partida->jogador.estacao_atual->id != 3) {
        printf("Não é possível esquentar fora do fogão\n");
        return;
    }

    if (!partida->prato_atual.ativo) {
        printf("Selecione uma receita antes de esquentar seus ingredientes\n");
        return;
    }

    if (!partida->prato_atual.ingrediente_separado) {
        printf("Separe os ingredientes antes de esquentá-los\n");
        return;
    }

    if (!partida->prato_atual.corte) {
        printf("Corte os ingredientes antes de esquentá-los\n");
        return;
    }

    if (partida->prato_atual.cozinhar) {
        printf("Esse prato já foi cozido\n");
        return;
    }

    if (partida->prato_atual.id_receita == 12) {
        printf("Não se esquenta salada!\n");
        return;
    }

    partida->prato_atual.cozinhar = 1;
    printf("Ingredientes esquentados com sucesso!\n");

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void montar_pedido(jogo *partida)
{
    if (partida->jogador.estacao_atual == NULL ||
        partida->jogador.estacao_atual->id != 4) {
        printf("Não é possível montar fora da estação de montagem\n");
        return;
    }

    if (!partida->prato_atual.ativo) {
        printf("Escolha uma receita antes de montá-la\n");
        return;
    }

    if (!partida->prato_atual.ingrediente_separado) {
        printf("Separe os ingredientes antes de montar\n");
        return;
    }

    if (!partida->prato_atual.corte) {
        printf("Corte os ingredientes antes de montá-los\n");
        return;
    }

    if (!partida->prato_atual.cozinhar &&
        partida->prato_atual.id_receita != 12) {
        printf("Esquente os ingredientes\n");
        return;
    }

    receita *r = busca_receita(partida->prato_atual.id_receita);

    if (r == NULL) {
        printf("Receita não encontrada\n");
        return;
    }

    if (!push(&partida->bancada, r->id, r->nome)) {
        printf("Erro na hora de empilhar pratos\n");
        return;
    }

    printf("Prato \"%s\" montado com sucesso\n", r->nome);

    partida->prato_atual.ativo = 0;
    partida->prato_atual.id_receita = 0;
    partida->prato_atual.ingrediente_separado = 0;
    partida->prato_atual.corte = 0;
    partida->prato_atual.cozinhar = 0;

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void descartar_prato(jogo *partida, const prato *topo)
{
    printf("Prato \"%s\" descartado! (-20 pontos)\n", topo->nome);

    pop(&partida->bancada);
    partida->pontuacao -= 20;

    if (partida->pontuacao < 0)
        partida->pontuacao = 0;

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void confirmar_entrega(jogo *partida, const prato *topo)
{
    fila_no *primeiro = consultar_primeiro(&partida->pedidos);

    if (primeiro == NULL) {
        printf("Não tem nenhum pedido pendente para entregar\n");
        return;
    }

    if (strcmp(topo->nome, primeiro->prato) != 0) {
        printf("O prato não corresponde ao pedido\n");
        printf("Pedido esperado: %s | Prato no topo: %s\n",
               primeiro->prato, topo->nome);
        printf("Entrega recusada.\n");
        return;
    }

    if (partida->turno > primeiro->prazo) {
        printf("O tempo acabou, você perdeu 50 pontos e 1 vida.\n");
        partida->pontuacao -= 50;

        if (partida->pontuacao < 0)
            partida->pontuacao = 0;

        partida->vidas--;
    } else {
        int bonus = (primeiro->prazo - partida->turno) * 10;
        partida->pontuacao += 100 + bonus;

        printf("Pedido entregue com sucesso\n");
        printf("+100 pontos + %d de bônus = %d pontos ganhos\n",
               bonus, 100 + bonus);
    }

    pop(&partida->bancada);

    fila_no *removido = remover(&partida->pedidos);
    free(removido);

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

static void entregar_pedido(jogo *partida)
{
    if (partida->jogador.estacao_atual == NULL ||
        partida->jogador.estacao_atual->id != 5) {
        printf("Pratos só podem ser entregues na área de entrega\n");
        return;
    }

    if (pilha_vazia(&partida->bancada)) {
        printf("Não há nada para ser entregue agora\n");
        return;
    }

    pilha_no *topo = peek(&partida->bancada);

    printf("\nPrato no topo da bancada: %s (id %d)\n",
           topo->elemento.nome, topo->elemento.id_receita);

    printf("[1] Entregar este prato\n");
    printf("[2] Descartar este prato (-20 pontos)\n");
    printf("[0] Cancelar\n");
    printf("Escolha: ");

    int acao;
    int leitura = ler_inteiro(&acao);

    if (leitura == 0)
        return;

    if (leitura < 0) {
        printf("Entrada inválida\n");
        return;
    }

    if (acao == 0) {
        printf("Operação cancelada\n");
        return;
    }

    if (acao == 2) {
        descartar_prato(partida, &topo->elemento);
        return;
    }

    if (acao == 1) {
        confirmar_entrega(partida, &topo->elemento);
        return;
    }

    printf("Opção inválida. Escolha 0, 1 ou 2.\n");
}

static void passar_turno(jogo *partida)
{
    printf("Passou o turno\n");

    partida->turno++;
    gerar_pedido(&partida->pedidos, partida->turno, &partida->proximo_id);
}

int inicializa_jogo(jogo *partida)
{
    if (partida == NULL)
        return 0;

    partida->estoque = NULL;
    partida->estacoes.inicio = NULL;
    partida->estacoes.fim = NULL;
    partida->estacoes.tamanho = 0;
    partida->jogador.estacao_atual = NULL;

    partida->turno = 0;
    partida->pontuacao = 0;
    partida->vidas = 3;
    partida->proximo_id = 1;
    partida->prato_atual = (preparo){0};

    inicializa_fila(&partida->pedidos);
    inicializa_pilha(&partida->bancada);

    partida->estoque = cria_lista();

    if (partida->estoque == NULL)
        return 0;

    inicializa_estoque(partida->estoque);
    cria_lista_dupla(&partida->estacoes, &partida->jogador);
    montar_receitas();

    return 1;
}

void finaliza_jogo(jogo *partida)
{
    if (partida == NULL)
        return;

    liberar_nos(&partida->pedidos);
    libera_pilha(&partida->bancada);

    while (partida->estacoes.inicio != NULL) {
        int id = partida->estacoes.inicio->id;
        remove_estacao(&partida->estacoes, id);
    }

    destroi_lista(partida->estoque);
    partida->estoque = NULL;
}

void executa_acao(jogo *partida, int opcao)
{
    switch (opcao) {
        case 0:
            printf("Encerrando jogo...\n");
            break;

        case 1:
            consultar_pedidos(&partida->pedidos);
            break;

        case 2:
            consultar_estoque(partida);
            break;

        case 3:
            avancar_estacao(partida);
            break;

        case 4:
            voltar_estacao(partida);
            break;

        case 5:
            pegar_ingredientes(partida);
            break;

        case 6:
            cortar_ingredientes(partida);
            break;

        case 7:
            esquentar_ingredientes(partida);
            break;

        case 8:
            montar_pedido(partida);
            break;

        case 9:
            entregar_pedido(partida);
            break;

        case 10:
            passar_turno(partida);
            break;

        default:
            printf("Por favor, digite um número de 0 a 10\n");
            break;
    }
}
