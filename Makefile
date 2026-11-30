CC = gcc

INC_DIR = include
SRC_DIR = src
OBJ_DIR = obj
TEST_DIR = tests

CFLAGS = -std=c23 -Wall -Wextra -Wpedantic -g -I$(INC_DIR) -fsanitize=address
DEPFLAGS = -MMD -MP

TARGET = programa

SRC = $(filter-out $(SRC_DIR)/teste_%.c, $(wildcard $(SRC_DIR)/*.c))
OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

TESTS = teste_lista_simples teste_lista_dupla teste_pilha teste_fila

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TESTS)
	@echo ""
	@echo "========== EXECUTANDO TESTES =========="
	@for t in $(TESTS); do \
		echo ""; \
		echo ">>> $$t"; \
		./$$t || exit 1; \
	done
	@echo ""
	@echo "========== FIM DOS TESTES =========="

teste_lista_simples: $(TEST_DIR)/teste_lista_simples.c $(OBJ_DIR)/ingredientes.o
	$(CC) $(CFLAGS) $^ -o $@

teste_lista_dupla: $(TEST_DIR)/teste_lista_dupla.c $(OBJ_DIR)/lista_dupla.o
	$(CC) $(CFLAGS) $^ -o $@

teste_pilha: $(TEST_DIR)/teste_pilha.c $(OBJ_DIR)/pilha.o
	$(CC) $(CFLAGS) $^ -o $@

teste_fila: $(TEST_DIR)/teste_fila.c $(OBJ_DIR)/pedidos.o $(OBJ_DIR)/receitas.o
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET) $(TESTS)

-include $(DEP)

.PHONY: all run clean test