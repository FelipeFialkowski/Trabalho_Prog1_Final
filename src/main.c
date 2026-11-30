#include <stdio.h>
#include <stdlib.h>
#include "ingredientes.h"
#include "lista_dupla.h"
#include "menu.h"
#include "time.h"
#include "pedidos.h"   
#include "receitas.h" 
#include "pilha.h"
#include "jogo.h"

int main(){
    
    srand(time(NULL));

    // Inicialização do jogo
    variaveis jogo = {0};
    
    jogo.turno = 0;
    jogo.pontuacao = 0;
    jogo.vidas = 3;
    jogo.proximo_id = 1;

    char entrada[50];
    int opcao = -1;

    inicializa_jogo(&jogo);
    
    while (opcao != 0 && jogo.pontuacao < 500 && jogo.vidas > 0){

        if(jogo.pontuacao < 0){
            jogo.pontuacao = 0;
        }
        imprime_menu(&jogo.j, jogo.turno, jogo.pontuacao, jogo.vidas);
       
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) 
            break;

        char *fim;
        long numero = strtol(entrada, &fim, 10);

        //Verifica se foi digitado um numero valido
        if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
            printf("Digite apenas números\n");
            continue;
        }

        opcao = (int) numero;

        switch(opcao){

            case 0:
                printf("Encerrando jogo....\n");
                break;

            //Consultar pedidos pendentes
            case 1:
                ver_pedidos(&jogo);
                break;

            //consultar estoque
            case 2:
                ver_estoque(&jogo);
                break;

            // Avança uma estação
            case 3:
                avancar_estacao(&jogo);
                break;

            // Volta uma estação
            case 4:
                voltar_estacao(&jogo);
                break;

            //pegar ingredientes
            case 5:
                separ_ingredientes(&jogo);
                break;
            
            //cortar ingredientes
            case 6:
                cortar(&jogo);
                break;

            //esquentar ingredientes
            case 7:
                cozinhar(&jogo);
                break;

            //montar pedido
            case 8:
                montar(&jogo);
                break;
            
            //Entregar pedido
            case 9:
                entregar_pedido(&jogo);
                break;
            
            //Deixa turno passar
            case 10:
                passar_turno_voluntariamente(&jogo);
                break;

            //Caso digite um número errado
            default:
                printf("Por favor, digite um numero de 0 a 10\n");
                break;
        }
    }

    printf("_____________________________\n");
    if (jogo.pontuacao >= 500) {
        printf("Parabéns você venceu!");
    }
    else if(jogo.vidas <= 0){
        printf("Parabéns você perdeu! XD");
    }

    liberar_nos(&jogo.pedidos);
    for (int i = 1; i < 6; i++)
        remove_estacao(&jogo.estacoes, i);
    destroi_lista(jogo.estoque);
    libera_pilha(&jogo.bancada);
}