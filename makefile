# Nome do executável
TARGET = vinicius_mariano_lexico

# Compilador
CC = gcc

# Flags de compilação
CFLAGS = -Wall -Wextra -std=c99 -g

# Arquivos fonte
SRCS = vinicius_mariano_lexico.c

# Arquivos objeto (gerados a partir dos arquivos fonte)
OBJS = $(SRCS:.c=.o)

# Regra padrão (compila o programa)
all: $(TARGET)

# Regra para compilar o executável
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Regra para compilar cada arquivo objeto
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Regra para limpar arquivos gerados
clean:
	rm -f $(OBJS) $(TARGET)

# Regra para executar o programa
run: $(TARGET)
	./$(TARGET)

# Regra para limpar e recompilar
rebuild: clean all

# Regra para limpar, recompilar e executar
rerun: rebuild run

# Indica que as regras "clean", "run", "rebuild" e "rerun" não são arquivos
.PHONY: clean run rebuild rerun