#include "lista_dupla.h"

void verificar_lista(int condicao, const char *mensagem) {
    if (condicao)
        printf("[OK] %s\n", mensagem);
    else
        printf("[NO BUENO] %s\n", mensagem);
}

int main(void) {
    printf("\nTeste lista dupla\n");

    lista_dupla lista;
    jogador j;

    cria_lista_dupla(&lista, &j);

    verificar_lista(lista.inicio != NULL, "Incio de lista valido");
    verificar_lista(lista.fim != NULL, "fim de lista valido");
    verificar_lista(lista.tamanho == 5, "Lista tem 5 estaçoes");
    verificar_lista(j.estacao_atual == lista.inicio, "Jogador começa na primeira estação");
    verificar_lista(lista.inicio->id == 1, "Primeira estação tem id 1 (Estoque)");
    verificar_lista(lista.fim->id == 5, "Ultima estação tem id 5 (Entrega)");

    printf("\nPercorrendo para frente\n");
    lista_dupla_no *atual = lista.inicio;
    int ids_frente[] = {1, 2, 3, 4, 5};
    int i = 0;
    int ok_frente = 1;

    while (atual != NULL) {
        if (atual->id != ids_frente[i]) {
            ok_frente = 0;
            break;
        }
        printf("Estação id %d: %s\n", atual->id, atual->nome);
        atual = atual->prox;
        i++;
    }
    verificar_lista(ok_frente && i == 5, "Andar pra frente esta certo");

    printf("\nPercorrendo para tras\n");
    atual = lista.fim;
    int ids_tras[] = {5, 4, 3, 2, 1};
    i = 0;
    int ok_tras = 1;

    while (atual != NULL) {
        if (atual->id != ids_tras[i]) {
            ok_tras = 0;
            break;
        }
        printf("  Estação id %d: %s\n", atual->id, atual->nome);
        atual = atual->ant;
        i++;
    }
    verificar_lista(ok_tras && i == 5, "Andar pra tras ta certo");

    lista_dupla_no *est2 = localiza_estacao(&lista, 2);
    verificar_lista(est2 != NULL, "Localizou estação 2");
    verificar_lista(est2->ant != NULL && est2->ant->id == 1, "Vizinho anterior da estação 2 é a  1");
    verificar_lista(est2->prox != NULL && est2->prox->id == 3, "Vizinho próximo da estação 2 é a  3");

    lista_dupla_no *est1 = localiza_estacao(&lista, 1);
    verificar_lista(est1->ant == NULL, "Primeira estação não tem anterior");
    verificar_lista(est1->prox != NULL && est1->prox->id == 2, "Proxima estação do incio é a 2");

    lista_dupla_no *est5 = localiza_estacao(&lista, 5);
    verificar_lista(est5->prox == NULL, "Última estação não tem próximo");
    verificar_lista(est5->ant != NULL && est5->ant->id == 4, "Anterior da última é 4");

    verificar_lista(j.estacao_atual->id == 1, "Jogador esta no estoque");

    verificar_lista(avancar(&j) == true, "Avançou");
    verificar_lista(j.estacao_atual->id == 2, "Jogador esta no corte");

    verificar_lista(avancar(&j) == true, "Avançou");
    verificar_lista(j.estacao_atual->id == 3, "Jogador esta no fogão");

    verificar_lista(voltar(&j) == true, "Voltou uma estação");
    verificar_lista(j.estacao_atual->id == 2, "Jogador voltou para o corte");

    j.estacao_atual = lista.inicio;
    verificar_lista(voltar(&j) == false, "Não da pra voltar mais");

    j.estacao_atual = lista.fim;
    verificar_lista(avancar(&j) == false, "Não da pra avançar mais");

    insere_meio(&lista, 2, 99, "Lavagem");
    verificar_lista(lista.tamanho == 6, "Tamanho agora é 6");

    lista_dupla_no *nova = localiza_estacao(&lista, 99);
    verificar_lista(nova != NULL, "Nova estação foi encontrada");
    verificar_lista(nova->ant != NULL && nova->ant->id == 2, "Anterior da nova estação é 2");
    verificar_lista(nova->prox != NULL && nova->prox->id == 3, "Próximo da nova estação é 3");

    lista_dupla_no *est2b = localiza_estacao(&lista, 2);
    verificar_lista(est2b->prox == nova, "Estação 2 agora aponta para a nova");
    lista_dupla_no *est3 = localiza_estacao(&lista, 3);
    verificar_lista(est3->ant == nova, "Estação 3 agora tem a nova como anterior");

    remove_estacao(&lista, 99);
    verificar_lista(lista.tamanho == 5, "Tamanho voltou a ser 5");
    verificar_lista(localiza_estacao(&lista, 99) == NULL, "Estação 99 não existe mais");

    est2b = localiza_estacao(&lista, 2);
    est3  = localiza_estacao(&lista, 3);
    verificar_lista(est2b->prox == est3, "2 aponta para 3");
    verificar_lista(est3->ant == est2b, "3 aponta para 2");

    remove_estacao(&lista, 1);   // remove o início
    verificar_lista(lista.inicio != NULL && lista.inicio->id == 2, "Novo início é a 2");
    verificar_lista(lista.inicio->ant == NULL, "Inicio não tem anterior");
    verificar_lista(lista.tamanho == 4, "Tamanho é 4");

    remove_estacao(&lista, 5);   // remove o fim
    verificar_lista(lista.fim != NULL && lista.fim->id == 4, "Novo fim é a estação 4");
    verificar_lista(lista.fim->prox == NULL, "O fim não tem proximo");
    verificar_lista(lista.tamanho == 3, "Tamanho é 3");

    //insere no inicio e no fim
    insere_inicio(&lista, 10, "Entrada");
    verificar_lista(lista.inicio->id == 10, "Inseriu no começo");
    verificar_lista(lista.inicio->prox->id == 2, "Próximo início é 2");
    verificar_lista(lista.inicio->ant == NULL, "começo não tem anterior");

    insere_fim(&lista, 20, "Saida");
    verificar_lista(lista.fim->id == 20, "Inseriu no fim");
    verificar_lista(lista.fim->ant->id == 4, "Anterior do novo fim é 4");
    verificar_lista(lista.fim->prox == NULL, "O fim não tem proximo");

    // Remove todas as estações
    while (lista.inicio != NULL) {
        remove_estacao(&lista, lista.inicio->id);
    }
    verificar_lista(lista.inicio == NULL && lista.fim == NULL, "Lista esta vazia");
    verificar_lista(lista.tamanho == 0, "Tamanho final é 0");

    printf("\nfim da lista dupla\n");
    return 0;
}