========================== Trabalho final da disciplina Programação 1 ==========================

Grupo composto por Felipe Fialkowski(GRR20262213) e Fernando Augusto Schlichta Kojima (GRR20264302).

Instruções para compilação:

make clean:
    Apaga os arquivos compilados

make:
    Compila o codigo e cria o arquivo executavel programa

make run: 
    Compila o codigo e executa o programa

make test:
    Compila os arquivos de teste e executa eles

_______________________________________________________________________________________________________

Comandos do jogo:                                       Explicação:

    [1] Consultar pedidos                               Mostra ao usuarios os pedidos pendentes.
    [2] Consultar estoque                               Mostra ao usuarios os ingredientes no estoque (o jogador deve estar na estação estoque).
    [3] Ir para proxima estacao                         Avança para a proxima estação e aumenta um turno.
    [4] Ir para estacao anterior                        Volta para a estação anterior e aumenta um turno.
    [5] Pegar Ingredientes                              Pega os ingredientes necessários para fazer a receita que o usuários escolher.
    [6] Cortar                                          Realiza a ação de cortar na estação de corte.
    [7] Cozinhar                                        Realiza a ação de cozinhar na estação fogão.                     
    [8] Montar Prato                                    Realiza a ação de montar o prato na estação de montagem.
    [9] Entregar Prato                                  Realiza a ação de entregar o prato na estação de entrega.
    [10] Aguradar voluntariamente                       Deixa o turno passar sem fazer nenhuma ação.
    [0] Sair do jogo                                    Sai do jogo.
______________________________________________________________________________________________________

Funcionamento do jogo:

    O jogo se inspira em outros jogos que funcionam como um simulador de cozinha, em que a cada 3 turnos um pedido é gerado sob limite de 5 pedidos máximos. O jogador consulta os pedidos pendentes, e então se dirige ao estoque, visualiza os ingredientes disponíveis e escolhe pegar os ingredientes necessários para realizar a receita que escolher, após isso ele passa por cada estação que a receita necessita para montar o prato, e então se dirige a estação de entrega e entrega o prato ao cliente, os pedidos possuem um prazo máximo de 25 turnos, caso esse tempo ultrapasse o jogador perderá 50 pontos, mas se conseguir entregar a tempo ganha 100 pontos + bonus por turno adiantado. Caso ele perca o pedido ele perderá 1 vida (inicia com 3 vidas), caso elas cheguem a zero ele perde.

______________________________________________________________________________________________________

Estruturas de dados utilizadas:

    Lista Simples:

        A lista simples foi utilizada para representar o estoque dos ingredientes, em que cada nó da lista é um ingrediente, representado por uma struct com seu nome, id e quantidade

    Lista Dupla:

        A lista dupla foi utilizada para representar as estações do jogo, em que cada nó da lista é uma estação, representada por uma struct com seu id e nome

    Fila:

        A fila foi utilizada para representar os pedidos dos clientes, em que cada nó é um pedido, representado por uma struct com seu id, nome, turno que foi pedido, prazo maximo e a pontuação recebedia
    
    Pilha:

        A pilha foi utilizada para representar os pratos feitos e que deverão ser entregues, cada nó da pilha é um prato, representado por uma struct com o nome e o id da receita. Ela é especiamente útil para que o pedido entregue seja o que esteja em seu topo

______________________________________________________________________________________________________

Instruções para testes:

    Para rodar os testes basta apenas digitar make test e ele mostrará o log dos testes feitos com cada estrutura de dado.

______________________________________________________________________________________________________

Limitações conhecidas:

    A principla limitação consiste na concentração da lógica do programa no main, que no presente momento é um desafio, mas isso mudará.
