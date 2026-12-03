CC      := clang
CFLAGS  := -std=c11 -O2 -g \
           -Wall -Wextra -Werror -Wpedantic -Wconversion -Wsign-conversion

SRC_DIR := src
OBJ_DIR := build
TARGET  := $(OBJ_DIR)/app

# Busca recursivamente todos os .c dentro de src/ e subpastas
SRCS    := $(shell find $(SRC_DIR) -name '*.c')
OBJS    := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Inclui automaticamente todas as subpastas de src/ para os headers (.h)
INC_DIRS  := $(shell find $(SRC_DIR) -type d)
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

.PHONY: all run clean

all: $(TARGET)

# Liga todos os arquivos objeto (.o) para gerar build/app
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Compila cada .c espelhando a árvore de subpastas dentro de build/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC_FLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf $(OBJ_DIR)
