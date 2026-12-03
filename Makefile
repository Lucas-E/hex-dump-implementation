# ==============================================================================
# Configurações do compilador e flags de compilação
# ==============================================================================

# Compilador C utilizado (o operador ':=' avalia a expressão imediatamente, uma única vez).
CC      := clang

# Flags passadas ao compilador em todas as etapas:
#   -std=c11          : usa o padrão C11 da linguagem C
#   -O2               : nível de otimização 2 (melhora desempenho sem comprometer muito o debug)
#   -g                : inclui símbolos de depuração (útil para gdb/lldb)
#   -Wall             : ativa os principais avisos (warnings) do compilador
#   -Wextra           : ativa avisos extras não cobertos por -Wall
#   -Werror           : trata qualquer aviso como erro, impedindo a compilação até corrigir
#   -Wpedantic        : exige conformidade estrita com o padrão ISO C11
#   -Wconversion      : avisa sobre conversões implícitas que podem alterar valores
#   -Wsign-conversion : avisa sobre conversões implícitas entre tipos com e sem sinal
CFLAGS  := -std=c11 -O2 -g \
           -Wall -Wextra -Werror -Wpedantic -Wconversion -Wsign-conversion

# ==============================================================================
# Diretórios e arquivos do projeto
# ==============================================================================

# Diretório raiz onde ficam os códigos-fonte (.c e .h).
SRC_DIR := src
# Diretório onde serão gerados os arquivos objeto (.o) e o executável final.
OBJ_DIR := build
# Caminho do executável final gerado pela compilação (build/app).
TARGET  := $(OBJ_DIR)/app

# Busca recursivamente todos os arquivos .c dentro de src/ e suas subpastas usando o comando shell 'find'.
SRCS    := $(shell find $(SRC_DIR) -name '*.c')

# Mapeia cada arquivo-fonte (src/caminho/arquivo.c) para o seu respectivo objeto (build/caminho/arquivo.o).
# $(patsubst padrão, substituição, lista) faz substituição de padrões em cada item da lista.
OBJS    := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Encontra todas as subpastas dentro de src/ e prefixa cada uma com '-I'
# (ex: -Isrc -Isrc/constants ...) para o compilador localizar automaticamente os headers (.h).
INC_DIRS  := $(shell find $(SRC_DIR) -type d)
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

# ==============================================================================
# Regras (targets) do Make
# ==============================================================================

# Declara alvos "falsos" (phony), ou seja, comandos que não representam nomes de arquivos reais.
# Isso evita conflitos caso exista algum arquivo chamado 'all', 'run' ou 'clean' na pasta.
.PHONY: all run clean

# Regra padrão (executada ao rodar apenas 'make'): constrói o executável final definido em TARGET.
all: $(TARGET)

# Regra de linkagem: junta todos os arquivos objeto (.o) em um único executável (build/app).
# Variáveis automáticas do Make:
#   $^ -> lista de todos os pré-requisitos desta regra (todos os arquivos em OBJS)
#   $@ -> nome do alvo desta regra (build/app)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Regra de padrão (pattern rule) para compilar cada arquivo .c em um arquivo objeto .o,
# espelhando a estrutura de subpastas de src/ dentro de build/.
#   @mkdir -p $(dir $@) -> cria as subpastas de destino caso não existam ('@' oculta o comando no terminal;
#                          $(dir $@) extrai apenas o diretório do alvo)
#   -c                  -> apenas compila para arquivo objeto (.o), sem linkar ainda
#   $<                  -> primeiro pré-requisito da regra (o arquivo .c correspondente)
#   $@                  -> alvo da regra (o arquivo .o correspondente)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC_FLAGS) -c $< -o $@

# Compila o projeto (caso esteja desatualizado) e executa o binário gerado.
run: all
	./$(TARGET)

# Remove completamente a pasta build/ (objetos e executável) para forçar uma recompilação limpa.
clean:
	rm -rf $(OBJ_DIR)
