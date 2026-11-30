#include "pilha.h"

void verificar_pilha(int condicao, const char *mensagem) {
    if (condicao)
        printf("[OK] %s\n", mensagem);
    else
        printf("[NO BUENO] %s\n", mensagem);
}

int main(void) {
    printf("\nTeste da pilha\n");

    pilha bancada;
    inicializa_pilha(&bancada);

    verificar_pilha(pilha_vazia(&bancada) == true, "Pilha ta vazia");
    verificar_pilha(peek(&bancada) == NULL, "peek da pilha é NULL");
    verificar_pilha(bancada.tamanho == 0, "Tamanho inicial é 0");

    verificar_pilha(push(&bancada, 11, "Hamburguer") == 1, "Empilhou Hamburguer");
    verificar_pilha(pilha_vazia(&bancada) == false, "Pilha não está vazia");
    verificar_pilha(bancada.tamanho == 1, "Tamanho virou 1 depois do push");

    verificar_pilha(push(&bancada, 12, "Salada") == 1, "Empilhou Salada");
    verificar_pilha(push(&bancada, 13, "Sopa") == 1, "Empilhou Sopa");
    verificar_pilha(bancada.tamanho == 3, "Tamanho virou 3 depois de 3 pushs");

    pilha_no *topo = peek(&bancada);
    verificar_pilha(topo != NULL, "peek valido");
    verificar_pilha(topo->elemento.id_receita == 13, "Topo é a Sopa (último empilhado)");
    verificar_pilha(strcmp(topo->elemento.nome, "Sopa") == 0, "Nome do topo é Sopa");

    verificar_pilha(bancada.tamanho == 3, "tamanho não alterado");
    verificar_pilha(peek(&bancada)->elemento.id_receita == 13, "Topo continua sendo Sopa");

    pop(&bancada);  // remove Sopa
    verificar_pilha(bancada.tamanho == 2, "Tamanho é 2 após pop");
    topo = peek(&bancada);
    verificar_pilha(topo != NULL && topo->elemento.id_receita == 12, "Novo topo é Salada");

    pop(&bancada);  // remove Salada
    verificar_pilha(bancada.tamanho == 1, "Tamanho é 1 após segundo pop");
    topo = peek(&bancada);
    verificar_pilha(topo != NULL && topo->elemento.id_receita == 11, "Novo topo é Hamburguer");

    pop(&bancada);  // remove Hamburguer
    verificar_pilha(pilha_vazia(&bancada) == true, "Pilha ficou vazia após remover todos");
    verificar_pilha(bancada.tamanho == 0, "Tamanho é 0");
    verificar_pilha(peek(&bancada) == NULL, "topo da pilha é vazio");

    pop(&bancada); 
    verificar_pilha(pilha_vazia(&bancada) == true, "pop em pilha vazia não quebra");
    verificar_pilha(peek(&bancada) == NULL, "o topo continua NULL");

    push(&bancada, 11, "Hamburguer");
    push(&bancada, 12, "Salada");
    push(&bancada, 13, "Sopa");
    push(&bancada, 11, "Hamburguer");

    //A ordem que tem que sair na pilha é hamburger,salada,sopa e outro hamburger
    int ids_esperados[] = {11, 13, 12, 11};
    const char *nomes_esperados[] = {"Hamburguer", "Sopa", "Salada", "Hamburguer"};

    int ok_ordem = 1;
    for (int i = 0; i < 4; i++) {
        topo = peek(&bancada);
        if (topo == NULL ||
            topo->elemento.id_receita != ids_esperados[i] ||
            strcmp(topo->elemento.nome, nomes_esperados[i]) != 0) {
            ok_ordem = 0;
            break;
        }
        pop(&bancada);
    }
    verificar_pilha(ok_ordem, "A ordem da pilha ta correta");
    verificar_pilha(pilha_vazia(&bancada) == true, "Pilha vazia");

    // Empilha alguns de novo só pra testar liberar
    push(&bancada, 11, "Hamburguer");
    push(&bancada, 12, "Salada");
    push(&bancada, 13, "Sopa");

    libera_pilha(&bancada);
    verificar_pilha(pilha_vazia(&bancada) == true, "libera_pilha deixou a pilha vazia");
    verificar_pilha(bancada.tamanho == 0, "Tamanho atual é 0");
    verificar_pilha(peek(&bancada) == NULL, "peek é NULL");

    // Chamar libera de novo não deve quebrar
    libera_pilha(&bancada);
    verificar_pilha(pilha_vazia(&bancada) == true, "libera_pilha em pilha já vazia não quebra");

    printf("\nFim dos testes da pilha\n");
    return 0;
}