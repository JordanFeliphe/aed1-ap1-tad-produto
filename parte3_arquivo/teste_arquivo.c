#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../parte1_tad/produto.h"

#define MAX_LINHA 256

/*
 * Leitura de produtos a partir do arquivo dados.txt
 *
 * Formato esperado por linha:
 *   codigo;nome;preco;quantidade;estoque_min
 *
 * A leitura usa fgets (linha inteira) e strtok para separar
 * os campos pelo delimitador ";". Evita scanf de proposito.
 */

int main(void) {
    FILE* arquivo = fopen("dados.txt", "r");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir o arquivo 'dados.txt'.\n");
        return 1;
    }

    char linha[MAX_LINHA];
    int contador = 0;

    printf("========== LEITURA DE PRODUTOS DO ARQUIVO ==========\n\n");

    while (fgets(linha, MAX_LINHA, arquivo) != NULL) {
        /* Remove a quebra de linha do final, se houver. */
        linha[strcspn(linha, "\n")] = '\0';

        /* Quebra a linha nos pontos-e-virgula e pega cada campo. */
        char* codigo    = strtok(linha, ";");
        char* nome      = strtok(NULL, ";");
        char* s_preco   = strtok(NULL, ";");
        char* s_qtd     = strtok(NULL, ";");
        char* s_est_min = strtok(NULL, ";");

        if (codigo == NULL || nome == NULL || s_preco == NULL || s_qtd == NULL || s_est_min == NULL) {
            fprintf(stderr, "Aviso: linha mal formatada, pulando.\n");
            continue;
        }

        /* Converte os campos numericos para os tipos corretos. */
        double preco = atof(s_preco);
        int quantidade = atoi(s_qtd);
        int estoque_min = atoi(s_est_min);

        Produto* p = produto_criar(codigo, nome, preco, quantidade, estoque_min);
        if (p != NULL) {
            produto_imprimir(p);
            if (produto_estoque_baixo(p)) {
                printf("  *** ATENCAO: estoque abaixo do minimo! ***\n");
            }
            printf("\n");
            produto_destruir(p);
            contador++;
        }
    }

    fclose(arquivo);
    printf("Total de produtos lidos: %d\n", contador);

    return 0;
}
