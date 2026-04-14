#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <assert.h>
#include "../parte1_tad/produto.h"

/*
 * Testes do TAD Produto
 *
 * Cada funcao prepara seus proprios dados (fixture),
 * executa a operacao testada e verifica o resultado com assert.
 * Se qualquer assert falhar, o programa para e indica o erro.
 */

void teste_criar_e_destruir(void) {
    Produto* p = produto_criar("PRD-0001", "Cimento CP-II 50kg", 38.90, 120, 30);
    assert(p != NULL);
    produto_destruir(p);
    printf("teste_criar_e_destruir: OK\n");
}

void teste_get_codigo(void) {
    Produto* p = produto_criar("PRD-0042", "Tinta Latex 18L", 189.90, 45, 10);
    assert(strcmp(produto_get_codigo(p), "PRD-0042") == 0);
    produto_destruir(p);
    printf("teste_get_codigo: OK\n");
}

void teste_get_quantidade(void) {
    Produto* p = produto_criar("PRD-0100", "Argamassa AC-III 20kg", 29.50, 200, 50);
    assert(produto_get_quantidade(p) == 200);
    produto_destruir(p);
    printf("teste_get_quantidade: OK\n");
}

void teste_adicionar_estoque_valido(void) {
    Produto* p = produto_criar("PRD-0005", "Parafuso 5mm (caixa)", 12.00, 80, 20);

    /* Adiciona 50 unidades a um estoque de 80: deve ficar 130. */
    int resultado = produto_adicionar_estoque(p, 50);
    assert(resultado == 1);
    assert(produto_get_quantidade(p) == 130);

    produto_destruir(p);
    printf("teste_adicionar_estoque_valido: OK\n");
}

void teste_adicionar_estoque_invalido(void) {
    Produto* p = produto_criar("PRD-0006", "Fita Isolante 20m", 7.50, 60, 15);

    /* Valor negativo: deve ser rejeitado e a quantidade nao muda. */
    int resultado = produto_adicionar_estoque(p, -10);
    assert(resultado == 0);
    assert(produto_get_quantidade(p) == 60);

    /* Valor zero: tambem deve ser rejeitado. */
    resultado = produto_adicionar_estoque(p, 0);
    assert(resultado == 0);
    assert(produto_get_quantidade(p) == 60);

    produto_destruir(p);
    printf("teste_adicionar_estoque_invalido: OK\n");
}

void teste_estoque_baixo_sim(void) {
    /* Quantidade 5 menor que minimo 20: estoque baixo. */
    Produto* p = produto_criar("PRD-0010", "Lixa d'agua 220", 3.50, 5, 20);
    assert(produto_estoque_baixo(p) == 1);
    produto_destruir(p);
    printf("teste_estoque_baixo_sim: OK\n");
}

void teste_estoque_baixo_nao(void) {
    /* Quantidade 100 maior que minimo 30: estoque normal. */
    Produto* p = produto_criar("PRD-0011", "Prego 17x27 (kg)", 18.00, 100, 30);
    assert(produto_estoque_baixo(p) == 0);
    produto_destruir(p);
    printf("teste_estoque_baixo_nao: OK\n");
}

void teste_imprimir(void) {
    Produto* p = produto_criar("PRD-0099", "Massa Corrida 25kg", 45.00, 32, 10);
    printf("--- Saida esperada de produto_imprimir: ---\n");
    produto_imprimir(p);
    produto_destruir(p);
    printf("teste_imprimir: OK\n");
}

int main(void) {
    printf("========== TESTES DO TAD PRODUTO ==========\n\n");

    teste_criar_e_destruir();
    teste_get_codigo();
    teste_get_quantidade();
    teste_adicionar_estoque_valido();
    teste_adicionar_estoque_invalido();
    teste_estoque_baixo_sim();
    teste_estoque_baixo_nao();
    teste_imprimir();

    printf("\n========== TODOS OS TESTES PASSARAM ==========\n");
    return 0;
}
