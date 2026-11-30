#include "pedidos.h" 

void verificar_fila(int condicao, const char *mensagem) {
    if (condicao)
        printf("[OK] %s\n", mensagem);
    else
        printf("[NO BUENO] %s\n", mensagem);
}

int main(void) {
    printf("\nTeste Fila\n");

    fila pedidos;
    inicializa_fila(&pedidos);

    verificar_fila(pedidos.primeiro == NULL, "Fila criada, primeiro tem NULL");
    verificar_fila(pedidos.ultimo == NULL, "Fila criada, tem ultumo NULL");
    verificar_fila(pedidos.tamanho == 0, "Tamanho inicial é 0");
    verificar_fila(consultar_primeiro(&pedidos) == NULL, "Como a fila ainda é vazia o resultado vai ser NULL");

    insere(&pedidos, 1, "Hamburguer", 3, 13, 100);
    verificar_fila(pedidos.tamanho == 1, "Tamanho é 1");
    verificar_fila(pedidos.primeiro != NULL, "Primeiro não é NULL");
    verificar_fila(pedidos.ultimo != NULL, "Último não é NULL");
    verificar_fila(pedidos.primeiro == pedidos.ultimo, "Com 1 elemento, primeiro = ultimo");

    insere(&pedidos, 2, "Salada", 6, 16, 100);
    insere(&pedidos, 3, "Sopa", 9, 19, 100);
    verificar_fila(pedidos.tamanho == 3, "Tamanho é 3 após três inserções");
    verificar_fila(pedidos.primeiro != pedidos.ultimo, "Com vários elementos, primeiro é diferente do ultimo");

    fila_no *primeiro = consultar_primeiro(&pedidos);
    verificar_fila(primeiro != NULL, "consultar_primeiro é valido");
    verificar_fila(primeiro->id == 1, "Primeiro pedido tem id 1");
    verificar_fila(strcmp(primeiro->prato, "Hamburguer") == 0, "Primeiro pedido é Hamburguer");
    verificar_fila(primeiro->turno == 3, "Turno do primeiro pedido está correto");
    verificar_fila(primeiro->prazo == 13, "Prazo do primeiro pedido está correto");

    verificar_fila(pedidos.tamanho == 3, "consultar_primeiro não alterou o tamanho");
    verificar_fila(consultar_primeiro(&pedidos)->id == 1, "Primeiro continua sendo o id 1");

    fila_no *removido = remover(&pedidos);
    verificar_fila(removido != NULL, "remover retornou o nó removido");
    verificar_fila(removido->id == 1, "Removeu o primeiro (id 1 - Hamburguer)");
    verificar_fila(pedidos.tamanho == 2, "Tamanho é 2 após remover");
    free(removido);

    primeiro = consultar_primeiro(&pedidos);
    verificar_fila(primeiro != NULL && primeiro->id == 2, "Novo primeiro é id 2 (Salada)");

    removido = remover(&pedidos);
    verificar_fila(removido != NULL && removido->id == 2, "Removeu o id 2 (Salada)");
    free(removido);
    verificar_fila(pedidos.tamanho == 1, "Tamanho é 1");

    removido = remover(&pedidos);
    verificar_fila(removido != NULL && removido->id == 3, "Removeu o id 3 (Sopa)");
    free(removido);
    verificar_fila(pedidos.tamanho == 0, "Tamanho atual é 0");
    verificar_fila(pedidos.primeiro == NULL && pedidos.ultimo == NULL, "Fila ficou vazia");

    verificar_fila(consultar_primeiro(&pedidos) == NULL, "consultar_primeiro retornou NULL");
    removido = remover(&pedidos);
    verificar_fila(removido == NULL, "não da pra remover de uma fila vazia");
    verificar_fila(pedidos.tamanho == 0, "Tamanho continua 0");

    insere(&pedidos, 10, "Hamburguer", 1, 11, 100);
    insere(&pedidos, 11, "Salada", 2, 12, 100);
    insere(&pedidos, 12, "Sopa", 3, 13, 100);
    insere(&pedidos, 13, "Hamburguer", 4, 14, 100);

    int ids_esperados[] = {10, 11, 12, 13};
    const char *pratos_esperados[] = {"Hamburguer", "Salada", "Sopa", "Hamburguer"};
    int ok_fifo = 1;

    for (int i = 0; i < 4; i++) {
        primeiro = consultar_primeiro(&pedidos);
        if (primeiro == NULL ||
            primeiro->id != ids_esperados[i] ||
            strcmp(primeiro->prato, pratos_esperados[i]) != 0) {
            ok_fifo = 0;
            break;
        }
        removido = remover(&pedidos);
        free(removido);
    }
    verificar_fila(ok_fifo, "A ordem esta correta");
    verificar_fila(pedidos.tamanho == 0, "Fila vazia após tirar da fila");

    insere(&pedidos, 20, "Sopa", 5, 15, 100);
    insere(&pedidos, 21, "Salada", 6, 16, 100);
    insere(&pedidos, 22, "Hamburguer", 7, 17, 100);

    liberar_nos(&pedidos);
    verificar_fila(pedidos.primeiro == NULL, "liberar_nos deixou primeiro = NULL");
    verificar_fila(pedidos.ultimo == NULL, "liberar_nos deixou ultimo = NULL");
    verificar_fila(pedidos.tamanho == 0, "Tamanho é 0 após liberar");

    // Chamar liberar de novo não deve quebrar
    liberar_nos(&pedidos);
    verificar_fila(pedidos.tamanho == 0, "liberar_nos em fila já vazia não quebra");

    printf("\nFIm dos testes da fila\n");
    return 0;
}