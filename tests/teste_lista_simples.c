#include "ingredientes.h"

void verificar(int condicao, const char *mensagem) {
    if (condicao)
        printf("[OK] %s\n", mensagem);
    else
        printf("[NO BUENO!] %s\n", mensagem);
}

int main(void) {
    printf("\nTeste lista simples\n");

    lista_simples *lista = cria_lista();
    verificar(lista != NULL, "cria_lista ta valida");
    verificar(checa_vazia(lista) == 1, "Lista vazia");

    verificar(insere_ingrediente(lista, 1, "Pao", 5) == 1, "Inseriu Pao");
    verificar(insere_ingrediente(lista, 2, "Carne", 3) == 1, "Inseriu Carne");
    verificar(insere_ingrediente(lista, 3, "Queijo", 2) == 1, "Inseriu Queijo");
    verificar(checa_vazia(lista) == 0, "Lista nao esta vazia");
    verificar(lista->tamanho == 3, "Tamanho da lista é 3");

    ingrediente *p = busca_ingrediente(lista, 1);
    verificar(p != NULL && strcmp(p->nome, "Pao") == 0, "Achou pao");

    p = busca_ingrediente(lista, 2);
    verificar(p != NULL && p->quantidade == 3, "Achou carne com quantia correta");

    p = busca_ingrediente(lista, 99);
    verificar(p == NULL, "Busca por id falhou");

    verificar(tem_quantidade_suficiente(lista, 1, 3) == 1, "Tem pao suficiente");
    verificar(tem_quantidade_suficiente(lista, 1, 10) == 0, "Não tem pao o suficiente");
    verificar(tem_quantidade_suficiente(lista, 99, 1) == 0, "Ingrediente não existe");

    verificar(consome_ingrediente(lista, 1, 2) == 1, "Consumiu 2 unidades de Pao");
    p = busca_ingrediente(lista, 1);
    verificar(p != NULL && p->quantidade == 3, "Quantidade de Pao agora é 3");

    verificar(consome_ingrediente(lista, 1, 10) == 0, "Não consegue consumir mais do que tem");
    verificar(consome_ingrediente(lista, 99, 1) == 0, "Não consegue consumir id que nao existe");

    verificar(remove_da_lista(lista, 2) == 1, "Removeu Carne");
    verificar(busca_ingrediente(lista, 2) == NULL, "Carne não existe mais na lista");
    verificar(lista->tamanho == 2, "Tamanho da lista agora é 2");

    // Remove o primeiro (que agora é Queijo, por que  inserimos ele no começo)
    verificar(remove_da_lista(lista, 3) == 1, "Removeu Queijo");
    verificar(lista->tamanho == 1, "Tamanho da lista agora é 1");

    // Remove o ultimo
    verificar(remove_da_lista(lista, 1) == 1, "Removeu Pao");
    verificar(checa_vazia(lista) == 1, "Lista agora é vazia");
    verificar(lista->tamanho == 0, "Tamanho = 0");

    // Tentar remover de lista vazia
    verificar(remove_da_lista(lista, 1) == 0, "não da pra remover da lista vazia");

    verificar(busca_ingrediente(lista, 1) == NULL, "Busca em lista vazia não da em nada");
    verificar(consome_ingrediente(lista, 1, 1) == 0, "Consumir em lista vazia não consome nada");
    verificar(tem_quantidade_suficiente(lista, 1, 1) == 0, "Lista vazia não tem quantidade...");

    destroi_lista(lista);
    printf("\n[OK] Lista evicerada\n");

    printf("\nacabaram os testes da lista simples\n");
    return 0;
}