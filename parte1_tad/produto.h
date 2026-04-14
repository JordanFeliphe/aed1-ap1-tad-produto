#ifndef PRODUTO_H
#define PRODUTO_H

/*
 * TAD Produto - Interface
 *
 * Este arquivo declara o tipo Produto e as operacoes disponiveis.
 * O usuario do TAD nao conhece os campos internos: trabalha apenas
 * com um ponteiro opaco, garantindo o encapsulamento.
 */

typedef struct Produto Produto;

/* Cria um novo produto na memoria dinamica.
 * Retorna o ponteiro para o produto criado, ou NULL em caso de falha. */
Produto* produto_criar(const char* codigo, const char* nome, double preco, int quantidade, int estoque_min);

/* Libera a memoria ocupada pelo produto. */
void produto_destruir(Produto* p);

/* Imprime na tela todos os dados do produto. */
void produto_imprimir(const Produto* p);

/* Retorna o codigo do produto (chave unica). */
const char* produto_get_codigo(const Produto* p);

/* Retorna a quantidade atual em estoque. */
int produto_get_quantidade(const Produto* p);

/* Acrescenta unidades ao estoque do produto.
 * Aceita apenas valores positivos.
 * Retorna 1 em sucesso e 0 em falha. */
int produto_adicionar_estoque(Produto* p, int qtd);

/* Verifica se o estoque esta abaixo do minimo configurado.
 * Retorna 1 se estiver baixo e 0 caso contrario. */
int produto_estoque_baixo(const Produto* p);

#endif
