CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iparte1_tad

P1_DIR = parte1_tad
P2_DIR = parte2_testes
P3_DIR = parte3_arquivo

all: teste_produto teste_arquivo

# Parte 1: compila a implementacao do TAD
produto.o: $(P1_DIR)/produto.c $(P1_DIR)/produto.h
	$(CC) $(CFLAGS) -c $(P1_DIR)/produto.c -o produto.o

# Parte 2: testes com fixtures e assert
teste_produto: $(P2_DIR)/teste_produto.c produto.o
	$(CC) $(CFLAGS) $(P2_DIR)/teste_produto.c produto.o -o teste_produto

# Parte 3: leitura do arquivo dados.txt
teste_arquivo: $(P3_DIR)/teste_arquivo.c produto.o
	$(CC) $(CFLAGS) $(P3_DIR)/teste_arquivo.c produto.o -o teste_arquivo

clean:
	rm -f *.o teste_produto teste_arquivo teste_produto.exe teste_arquivo.exe

# Roda os testes da Parte 2
run_testes: teste_produto
	./teste_produto

# Roda a leitura da Parte 3
# Precisa entrar em parte3_arquivo para o fopen achar dados.txt
run_arquivo: teste_arquivo
	cd $(P3_DIR) && ../teste_arquivo

.PHONY: all clean run_testes run_arquivo
