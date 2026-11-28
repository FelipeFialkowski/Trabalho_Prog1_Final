#include <stdio.h>
#include <stdlib.h>
#include "ingredientes.h"
#include "lista_dupla.h"
#include "menu.h"
#include "time.h"
#include "pedidos.h"   
#include "receitas.h" 
#include "pilha.h"

int main(){
    
    srand(time(NULL));

    lista_simples *estoque = cria_lista();
    inicializa_estoque(estoque);

    fila pedidos;
    inicializa_fila(&pedidos);

    lista_dupla estacoes;
    jogador j;
    cria_lista_dupla(&estacoes, &j);
    
    char entrada[50];
    int turno = 0;
    int pontuacao = 0;
    int vidas = 3;
    int proximo_id = 1;
    preparo prato_atual = {0};
    pilha bancada;
    inicializa_pilha(&bancada);

    montar_receitas();
    

    int opcao = -1;
    while (opcao != 0 && pontuacao < 500 && vidas > 0){

        if(pontuacao < 0)
            pontuacao = 0;

        imprime_menu(&j, turno, pontuacao, vidas);
       
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) 
            break;

        char *fim;
        long numero = strtol(entrada, &fim, 10);

        // Verifica se foi digitado um numero valido
        if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
            printf("Digite apenas números\n");
            continue;
        }

        opcao = (int) numero;

        switch(opcao){

            case 0:
                printf("Encerrando jogo....");
                break;

            //Consultar pedidos pendentes
            case 1:
                consultar_pedidos(&pedidos);
                break;
            //consultar estoque
            case 2:
                if(j.estacao_atual->id != 1){
                    printf("\nNão é possivel ver o estoque...fora do estoque\n");
                    break;
                }
                imprime_lista(estoque);
                break;

            // Avança uma estação
            case 3:
                if (avancar(&j)){
                    turno++;
                    gerar_pedido(&pedidos, turno, &proximo_id);
                    break;
                }
                printf("Não é possível avançar de estação\n");
                break;

            // Volta uma estação
            case 4:
                if(voltar(&j)){
                    turno++;
                    gerar_pedido(&pedidos, turno, &proximo_id);
                    break;
                }
                printf("Não é possível voltar de estação\n");
                break;

            //pegar ingredientes
            case 5:{
                if(j.estacao_atual->id != 1){
                    printf("Não é possivel pegar ingredientes fora do estoque\n");
                    break;
                }
                if(prato_atual.ativo){
                    printf("Ja ah um prato sendo feito");
                    break;
                }
                
                printf("\nReceitas Disponiveis:\n");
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

                if (fgets(entrada, sizeof(entrada), stdin) == NULL)
                    break;

                char *fim;
                long escolha = strtol(entrada, &fim, 10);
                if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
                    printf("Entrada inválida.\n");
                    break;
                }

                int id_receita = (int) escolha;
                if (id_receita == 0) {
                    printf("Operação cancelada.\n");
                    break;
                }

                receita *r = busca_receita(id_receita);
                if (r == NULL) {
                    printf("Receita não encontrada.\n");
                    break;
                }
                int pode_preparar = 1;
                for (int i = 0; i < r->qtd_ingredientes; i++) {
                    int id_ing = r->ingredientes[i].id_ingrediente;
                    int qtd_nec = r->ingredientes[i].quantidade;

                    if (!tem_quantidade_suficiente(estoque, id_ing, qtd_nec)) {
                        printf("Falta o ingrediente de id %d (precisa de %d)\n", id_ing, qtd_nec);
                        pode_preparar = 0;
                    }
                }

                if(!pode_preparar) {
                    printf("Não foi possível iniciar o preparo. Ingredientes insuficientes.\n");
                    break;
                }

                for (int i = 0; i < r->qtd_ingredientes; i++) {
                    int id_ing = r->ingredientes[i].id_ingrediente;
                    int qtd_nec = r->ingredientes[i].quantidade;
                    consome_ingrediente(estoque, id_ing, qtd_nec);
                }

                prato_atual.ativo = 1;
                prato_atual.id_receita = r->id;
                prato_atual.ingrediente_separado = 1;
                prato_atual.corte = 0;
                prato_atual.cozinhar = 0;

                printf("Ingredientes separados com sucesso para: %s\n", r->nome);
                turno++;
                gerar_pedido(&pedidos, turno, &proximo_id);
                break;
            }

            //cortar ingredientes
            case 6:
                if(j.estacao_atual->id != 2){
                    printf("Não é possivel cortar fora da tabua\n");
                    break;
                }

                if(!prato_atual.ativo){
                    printf("Selecione uma receita antes de cortar os ingredientes\n");
                    break;
                }

                if(!prato_atual.ingrediente_separado){
                    printf("Separe os ingredientes antes de cortalos\n");
                    break;
                }

                if(prato_atual.corte){
                    printf("Ingredientes ja cortados\n");
                    break;
                }

                prato_atual.corte = 1;
                printf("ingredientes cortados com sucesso");
                turno++;
                gerar_pedido(&pedidos,turno,&proximo_id);
                break;

            //esquentar ingredientes
            case 7:
                if(j.estacao_atual->id != 3){
                    printf("Não é possivel esquentar fora do fogão\n");
                    break;
                }

                if(!prato_atual.ativo){
                    printf("Selecione uma receita antes de esquentar seus ingredientes\n");
                    break;
                }

                if(!prato_atual.ingrediente_separado){
                    printf("Separe os ingredientes antes de esquentalos\n");
                    break;
                }

                if(!prato_atual.corte){
                    printf("Corte os ingredientes antes de esquentalos\n");
                    break;
                }

                if(prato_atual.cozinhar){
                    printf("Esse prato ja foi cozido\n");
                    break;
                }

                if(prato_atual.id_receita == 12){ //se o jog tivesse mais do que 3 receitas ficaria ruim fazer um if para cada receita que não precisse...
                    printf("Não se esquenta salada!\n");
                    break;
                }

                prato_atual.cozinhar = 1;
                printf("Ingredientes esquentados com sucesso!\n");
                turno++;
                gerar_pedido(&pedidos,turno,&proximo_id);
                break;

            //montar pedido
            case 8:{
                if(j.estacao_atual->id != 4){
                    printf("Não é possivel montar fora da estação de montagem\n");
                    break;
                }

                if(!prato_atual.ativo){
                    printf("Escolha uma receita antes de montala\n");
                    break;
                }

                if(!prato_atual.ingrediente_separado){
                    printf("Separe os ingredientes antes de montar\n");
                    break;
                }

                if(!prato_atual.corte){
                    printf("Corte os ingredientes antes de montalos\n");
                    break;
                }

                if(!prato_atual.cozinhar && prato_atual.id_receita != 12){
                    printf("Esquente os ingredientes\n");
                    break;
                }

                receita *re = busca_receita(prato_atual.id_receita);
                if(re == NULL){
                    printf("receita não encontrada");
                    break;
                }

                if (!push(&bancada, re->id, re->nome)) {
                    printf("Erro na hora de empilhar pratos\n");
                    break;
                }

                printf("Prato \"%s\" montado com sucesso\n", re->nome);

                prato_atual.ativo = 0;
                prato_atual.id_receita = 0;
                prato_atual.ingrediente_separado = 0;
                prato_atual.corte = 0;
                prato_atual.cozinhar = 0;

                turno++;
                gerar_pedido(&pedidos, turno, &proximo_id);
                break;
            }

            //Entregar pedido
            case 9:{
                if(j.estacao_atual->id != 5){
                    printf("Pratos só podem ser entregados na area de entrega\n");
                    break;
                }

                if(pilha_vazia(&bancada)){
                    printf("Não ah nada para ser entregue agora\n");
                    break;
                }

                pilha_no *topo = peek(&bancada);
                    printf("\nPrato no topo da bancada: %s (id %d)\n", 
                        topo->elemento.nome, topo->elemento.id_receita);

                printf("[1] Entregar este prato\n");
                printf("[2] Descartar este prato (-20 pontos)\n");
                printf("[0] Cancelar\n");
                printf("Escolha: ");

                if (fgets(entrada, sizeof(entrada), stdin) == NULL)
                    break;

                char *final;
                long escolhas = strtol(entrada, &final, 10);
                if (final == entrada || (*final != '\n' && *final != '\0')) {
                    printf("Entrada inválida\n");
                    break;
                }

                int acao = (int) escolhas;

                //cancela o pedido
                if (acao == 0) {
                    printf("Operação cancelada\n");
                    break;
                }

                //descarta o pedido
                if (acao == 2) {
                    printf("Prato \"%s\" descartado! (-20 pontos)\n", topo->elemento.nome);
                    pop(&bancada);
                    pontuacao -= 20;
                    if (pontuacao < 0) pontuacao = 0;

                    turno++;
                    gerar_pedido(&pedidos, turno, &proximo_id);
                    break;
                }

                //entrega o pedido

                if (acao == 1) {

                    fila_no *primeiro = consultar_primeiro(&pedidos);
                    if (primeiro == NULL) {
                        printf("Não tem nenhum pedido pendente para entregar\n");
                        break;
                    }

                    if (strcmp(topo->elemento.nome, primeiro->prato) != 0) {
                        printf("O prato não corresponde ao pedido\n");
                        printf("Pedido esperado: %s | Prato no topo: %s\n",primeiro->prato, topo->elemento.nome);
                        printf("Entrega recusada.\n");
                        break;   // estruturas permanecem intactas
                    }

                    if (turno > primeiro->prazo) {
                        printf("O tempo acabou, Você perdeu 50 pontos e 1 vida.\n");
                        pontuacao -= 50;
                        if (pontuacao < 0) pontuacao = 0;
                        vidas--;
                    } else {
                        int bonus = (primeiro->prazo - turno) * 10;
                        pontuacao += 100 + bonus;
                        printf("Pedido entregue com sucesso\n");
                        printf("+100 pontos + %d de bônus = %d pontos ganhos\n", bonus, 100 + bonus);
                    }

                    pop(&bancada);

                    fila_no *removido = remover(&pedidos);
                    if (removido != NULL)
                        free(removido);

                    turno++;
                    gerar_pedido(&pedidos, turno, &proximo_id);
                    break;
                }
                break;
            }
            //Deixa turno passar
            case 10:
                printf("Passou o turno\n");
                turno++;
                gerar_pedido(&pedidos, turno, &proximo_id);
                break;

            //Caso digite um número errado
            default:
                printf("Por favor, digite um numero de 0 a 7\n");
                break;
        }
    }
    if (pontuacao >= 500) {
        printf("Parabéns você venceu!");
    }
    else if (vidas <= 0){
        printf("Parabéns você perdeu!");
    }
    else{
        printf("Parabéns você desistiu!");
    }
    liberar_nos(&pedidos);
    for (int i = 1; i < 6; i++)
        remove_estacao(&estacoes, i);
    destroi_lista(estoque);
    libera_pilha(&bancada);
}