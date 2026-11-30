#include "jogo.h"


void ver_pedidos(variaveis *jogo){

    consultar_pedidos(&jogo->pedidos);
    return;
}

void ver_estoque(variaveis *jogo){
    if(jogo->j.estacao_atual->id != 1){
        printf("\nNão é possivel ver o estoque...fora do estoque\n");
        return;
    }
    imprime_lista(jogo->estoque);
    return;
}

void avancar_estacao(variaveis *jogo){


    if (avancar(&jogo->j)){
        jogo->turno++;
        gerar_pedido(&jogo->pedidos, jogo->turno, &jogo->proximo_id);
        return;
    }
    printf("Não é possível avançar de estação\n");
    return;

}

void voltar_estacao(variaveis *jogo){

     if(voltar(&jogo->j)){
        jogo->turno++;
        gerar_pedido(&jogo->pedidos, jogo->turno, &jogo->proximo_id);
        return;
    }
    printf("Não é possível voltar de estação\n");
    return;

}

void separ_ingredientes(variaveis *jogo){

    char entrada[50];

    if(jogo->j.estacao_atual->id != 1){
        printf("Não é possivel pegar ingredientes fora do estoque\n");
        return;
    }
    if(jogo->prato_atual.ativo){
        printf("Ja ah um prato sendo feito");
        return;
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
        return;

    char *fim;
    long escolha = strtol(entrada, &fim, 10);
    if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
        printf("Entrada inválida.\n");
        return;
    }

    int id_receita = (int) escolha;
    if (id_receita == 0) {
        printf("Operação cancelada.\n");
        return;
    }

    receita *r = busca_receita(id_receita);
    if (r == NULL) {
        printf("Receita não encontrada.\n");
        return;
    }
    int pode_preparar = 1;
    for (int i = 0; i < r->qtd_ingredientes; i++) {
        int id_ing = r->ingredientes[i].id_ingrediente;
        int qtd_nec = r->ingredientes[i].quantidade;

        if (!tem_quantidade_suficiente(jogo->estoque, id_ing, qtd_nec)) {
            printf("Falta o ingrediente de id %d (precisa de %d)\n", id_ing, qtd_nec);
            pode_preparar = 0;
        }
    }

    if(!pode_preparar) {
        printf("Não foi possível iniciar o preparo. Ingredientes insuficientes.\n");
        return;
    }

    for (int i = 0; i < r->qtd_ingredientes; i++) {
        int id_ing = r->ingredientes[i].id_ingrediente;
        int qtd_nec = r->ingredientes[i].quantidade;
        consome_ingrediente(jogo->estoque, id_ing, qtd_nec);
    }

    jogo->prato_atual.ativo = 1;
    jogo->prato_atual.id_receita = r->id;
    jogo->prato_atual.ingrediente_separado = 1;
    jogo->prato_atual.corte = 0;
    jogo->prato_atual.cozinhar = 0;

    printf("Ingredientes separados com sucesso para: %s\n", r->nome);
    jogo->turno++;
    gerar_pedido(&jogo->pedidos, jogo->turno, &jogo->proximo_id);
    return;
}

void cortar(variaveis *jogo){

    if(jogo->j.estacao_atual->id != 2){
        printf("Não é possivel cortar fora da tabua\n");
        return;
    }

    if(!jogo->prato_atual.ativo){
        printf("Selecione uma receita antes de cortar os ingredientes\n");
        return;
    }

    if(!jogo->prato_atual.ingrediente_separado){
        printf("Separe os ingredientes antes de cortalos\n");
        return;
    }

    if(jogo->prato_atual.corte){
        printf("Ingredientes ja cortados\n");
        return;
    }

    jogo->prato_atual.corte = 1;
    printf("ingredientes cortados com sucesso");
    jogo->turno++;
    gerar_pedido(&jogo->pedidos,jogo->turno,&jogo->proximo_id);
    return;

}

void cozinhar(variaveis *jogo){
    if(jogo->j.estacao_atual->id != 3){
        printf("Não é possivel esquentar fora do fogão\n");
        return;
    }

    if(!jogo->prato_atual.ativo){
        printf("Selecione uma receita antes de esquentar seus ingredientes\n");
        return;
    }

    if(!jogo->prato_atual.ingrediente_separado){
        printf("Separe os ingredientes antes de esquentalos\n");
        return;
    }

    if(!jogo->prato_atual.corte){
        printf("Corte os ingredientes antes de esquentalos\n");
        return;
    }

    if(jogo->prato_atual.cozinhar){
        printf("Esse prato ja foi cozido\n");
        return;
    }

    if(jogo->prato_atual.id_receita == 12){ //se o jog tivesse mais do que 3 receitas ficaria ruim fazer um if para cada receita que não precisse...
        printf("Não se esquenta salada!\n");
        return;
    }

    jogo->prato_atual.cozinhar = 1;
    printf("Ingredientes esquentados com sucesso!\n");
    jogo->turno++;
    gerar_pedido(&jogo->pedidos,jogo->turno,&jogo->proximo_id);
    return;
}

void montar(variaveis *jogo){

    if(jogo->j.estacao_atual->id != 4){
        printf("Não é possivel montar fora da estação de montagem\n");
        return;
    }

    if(!jogo->prato_atual.ativo){
        printf("Escolha uma receita antes de montala\n");
        return;
    }

    if(!jogo->prato_atual.ingrediente_separado){
        printf("Separe os ingredientes antes de montar\n");
        return;
    }

    if(!jogo->prato_atual.corte){
        printf("Corte os ingredientes antes de montalos\n");
        return;
    }

    if(!jogo->prato_atual.cozinhar && jogo->prato_atual.id_receita != 12){
        printf("Esquente os ingredientes\n");
        return;
    }

    receita *re = busca_receita(jogo->prato_atual.id_receita);
    if(re == NULL){
        printf("receita não encontrada");
        return;
    }

    if (!push(&jogo->bancada, re->id, re->nome)) {
        printf("Erro na hora de empilhar pratos\n");
        return;
    }

    printf("Prato \"%s\" montado com sucesso\n", re->nome);

    jogo->prato_atual.ativo = 0;
    jogo->prato_atual.id_receita = 0;
    jogo->prato_atual.ingrediente_separado = 0;
    jogo->prato_atual.corte = 0;
    jogo->prato_atual.cozinhar = 0;

    jogo->turno++;
    gerar_pedido(&jogo->pedidos,jogo->turno,&jogo->proximo_id);
    return;
}

void entregar_pedido(variaveis *jogo){

    char entrada[50];

    if(jogo->j.estacao_atual->id != 5){
        printf("Pratos só podem ser entregados na area de entrega\n");
        return;
    }

    if(pilha_vazia(&jogo->bancada)){
        printf("Não ah nada para ser entregue agora\n");
        return;
    }

    pilha_no *topo = peek(&jogo->bancada);
        printf("\nPrato no topo da bancada: %s (id %d)\n", 
            topo->elemento.nome, topo->elemento.id_receita);

    printf("[1] Entregar este prato\n");
    printf("[2] Descartar este prato (-20 pontos)\n");
    printf("[0] Cancelar\n");
    printf("Escolha: ");

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        return;

    char *final;
    long escolhas = strtol(entrada, &final, 10);
    if (final == entrada || (*final != '\n' && *final != '\0')) {
        printf("Entrada inválida\n");
        return;
    }

    int acao = (int) escolhas;

    //cancela o pedido
    if (acao == 0) {
        printf("Operação cancelada\n");
        return;
    }

    //descarta o pedido
    if (acao == 2) {
        printf("Prato \"%s\" descartado! (-20 pontos)\n", topo->elemento.nome);
        pop(&jogo->bancada);
        jogo->pontuacao -= 20;
        if (jogo->pontuacao < 0){
            jogo->pontuacao = 0;
        } 

        jogo->turno++;
        gerar_pedido(&jogo->pedidos, jogo->turno, &jogo->proximo_id);
        return;
    }

    //entrega o pedido

    if (acao == 1) {

        fila_no *primeiro = consultar_primeiro(&jogo->pedidos);
        if (primeiro == NULL) {
            printf("Não tem nenhum pedido pendente para entregar\n");
            return;
        }

        if (strcmp(topo->elemento.nome, primeiro->prato) != 0) {
            printf("O prato não corresponde ao pedido\n");
            printf("Pedido esperado: %s | Prato no topo: %s\n",primeiro->prato, topo->elemento.nome);
            printf("Entrega recusada.\n");
            return;   // estruturas permanecem intactas
        }

        if (jogo->turno > primeiro->prazo) {
            printf("O tempo acabou, Você perdeu 50 pontos e 1 vida.\n");
            jogo->pontuacao -= 50;
            if (jogo->pontuacao < 0){
                jogo->pontuacao = 0;
            }
            jogo->vidas--;
        } else {
            int bonus = (primeiro->prazo - jogo->turno) * 10;
            jogo->pontuacao += 100 + bonus;
            printf("Pedido entregue com sucesso\n");
            printf("+100 pontos + %d de bônus = %d pontos ganhos\n", bonus, 100 + bonus);
        }

        pop(&jogo->bancada);

        fila_no *removido = remover(&jogo->pedidos);
        if (removido != NULL)
            free(removido);

        jogo->turno++;
        gerar_pedido(&jogo->pedidos, jogo->turno, &jogo->proximo_id);
        return;
    }
    return;

}

void passar_turno_voluntariamente(variaveis *jogo){

    printf("Passou o turno\n");
        jogo->turno++;
        gerar_pedido(&jogo->pedidos, jogo->turno, &jogo->proximo_id);
        return;
}

void inicializa_jogo(variaveis *jogo){

    
    jogo->turno = 0;
    jogo->pontuacao = 0;
    jogo->vidas = 3;
    jogo->proximo_id = 1;

    jogo->estoque = cria_lista();

    inicializa_estoque(jogo->estoque);

    inicializa_fila(&jogo->pedidos);

    cria_lista_dupla(&jogo->estacoes, &jogo->j);

    inicializa_pilha(&jogo->bancada);

    montar_receitas();

}