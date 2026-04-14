#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produto.h"

/*
 * TAD Produto - Implementacao
 *
 * A definicao da struct fica somente neste arquivo.
 * Assim os campos ficam protegidos: nenhum codigo de fora
 * pode acessa-los diretamente, apenas pelas funcoes publicas.
 */

struct Produto {
    char codigo[20];
    char nome[100];
    double preco;
    int quantidade;
    int estoque_min;
};

Produto* produto_criar(const char* codigo, const char* nome, double preco, int quantidade, int estoque_min) {
    Produto* p = (Produto*) malloc(sizeof(Produto));
    if (p == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para Produto.\n");
        return NULL;
    }

    /* Copia segura: limita o tamanho ao do campo de destino
     * e garante o terminador nulo no final. */
    strncpy(p->codigo, codigo, sizeof(p->codigo) - 1);
    p->codigo[sizeof(p->codigo) - 1] = '\0';

    strncpy(p->nome, nome, sizeof(p->nome) - 1);
    p->nome[sizeof(p->nome) - 1] = '\0';

    p->preco = preco;
    p->quantidade = quantidade;
    p->estoque_min = estoque_min;
    return p;
}

void produto_destruir(Produto* p) {
    if (p != NULL) {
        free(p);
    }
}

void produto_imprimir(const Produto* p) {
    if (p == NULL) {
        printf("[Produto nulo]\n");
        return;
    }
    printf("=== Produto ===\n");
    printf("  Codigo:      %s\n", p->codigo);
    printf("  Nome:        %s\n", p->nome);
    printf("  Preco:       R$ %.2f\n", p->preco);
    printf("  Quantidade:  %d\n", p->quantidade);
    printf("  Estoque Min: %d\n", p->estoque_min);
    printf("================\n");
}

const char* produto_get_codigo(const Produto* p) {
    if (p == NULL) return NULL;
    return p->codigo;
}

int produto_get_quantidade(const Produto* p) {
    if (p == NULL) return -1;
    return p->quantidade;
}

int produto_adicionar_estoque(Produto* p, int qtd) {
    if (p == NULL) return 0;
    /* Regra de negocio: nao faz sentido adicionar zero ou negativo. */
    if (qtd <= 0) return 0;
    p->quantidade += qtd;
    return 1;
}

int produto_estoque_baixo(const Produto* p) {
    if (p == NULL) return 0;
    return (p->quantidade < p->estoque_min);
}
