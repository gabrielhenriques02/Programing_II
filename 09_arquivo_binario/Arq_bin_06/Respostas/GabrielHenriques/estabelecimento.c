#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector.h"
#include "estabelecimento.h"

struct Estabelecimento {
    tProduto **produtos;
    int qtdProdutos;
    int totalProdutos;
    char nomeEstab[50];
    float totalVendido;

};

/**
 * @brief Função para criar um novo estabelecimento.
 * @return Um ponteiro para o estabelecimento recém-criado. Se houver erro na alocação, o programa é encerrado.
 */
tEstabelecimento *CriaEstabelecimento() {
    tEstabelecimento *e = (tEstabelecimento *) calloc(1, sizeof(tEstabelecimento));
    if (e != NULL) {
        e->produtos = NULL;
        e->qtdProdutos = 0;
        e->totalProdutos = 0;
        e->totalVendido = 0;
        return e;
    }
    else {
        exit(1);
    }
}

/**
 * @brief Função para destruir um estabelecimento.
 * @param estabelecimento Um ponteiro para o estabelecimento a ser destruído.
 */
void DestroiEstabelecimento(tEstabelecimento *estabelecimento) {
    for (int i = 0; i < estabelecimento->qtdProdutos; i++) {
        DestroiProduto(estabelecimento->produtos[i]);
    }
    free(estabelecimento->produtos);
    free(estabelecimento);
}

/**
 * @brief Função para adicionar um produto a um estabelecimento.
 * @param estabelecimento Um ponteiro para o estabelecimento.
 * @param produto Um ponteiro para o produto a ser adicionado.
 */
void AdicionaProdutoEstabelecimento(tEstabelecimento *estabelecimento, tProduto *produto) {
    estabelecimento->produtos = (tProduto **) realloc(estabelecimento->produtos, (estabelecimento->qtdProdutos + 1)*sizeof(tProduto *));
    estabelecimento->produtos[estabelecimento->qtdProdutos] = produto;
    estabelecimento->qtdProdutos++;
}

/**
 * @brief Função para ler um estabelecimento de um arquivo binário.
 * Inicialmente, deverá ser lido o nome do arquivo binário pela entrada padrão.
 * O arquivo binário deverá ser composto por um inteiro que representa a quantidade de produtos no estabelecimento, seguido pelos produtos.
 * @param estabelecimento Um ponteiro para o estabelecimento a ser lido.
 */
void LeEstabelecimento(tEstabelecimento *estabelecimento) {
    scanf("%s\n", estabelecimento->nomeEstab);
    FILE *arq = fopen(estabelecimento->nomeEstab, "rb");
    fread(&estabelecimento->totalProdutos, 1, 4, arq);
    
    for (int i = 0; i < estabelecimento->totalProdutos; i++) {
        tProduto *p = LeProduto(arq);
        estabelecimento->totalVendido += GetPrecoProduto(p)*GetQuantidadeVendidaProduto(p);
        AdicionaProdutoEstabelecimento(estabelecimento, p);
        //como calcular o percentual vendido por cada produto? da pra fazer isso na main né... 
    }
    fclose(arq);

}

/**
 * @brief Função para obter o valor total de produtos vendidos em um estabelecimento.
 * @param estabelecimento Um ponteiro para o estabelecimento.
 * @return O valor total de produtos vendidos.
*/
float GetValorTotalVendidoEstabelecimento(tEstabelecimento *estabelecimento) {
    return estabelecimento->totalVendido;
}

/**
 * @brief Função para imprimir na tela um relatório de um estabelecimento, contendo o valor total vendido e a porcentagem de cada produto relativo ao total vendido.
 * O relatório começa com as linhas "Valor total vendido: R$ X.XX", "Produtos vendidos:" e
 * "Codigo;Nome;Preco;Quantidade vendida;Porcentagem" (cada mensagem em uma linha), 
 * seguidas de uma linha por produto no formato
 * Codigo;Nome;R$ Preco;Quantidade vendida;Porcentagem% (porcentagem com duas casas decimais).
 * @param estabelecimento Um ponteiro para o estabelecimento.
*/
void ImprimeRelatorioEstabelecimento(tEstabelecimento *estabelecimento) {
    printf("Valor total vendido: R$ %.2f\n", estabelecimento->totalVendido);
    printf("Produtos vendidos:\n");
    printf("Codigo;Nome;Preco;Quantidade vendida;Porcentagem\n");
    for (int i = 0; i < estabelecimento->totalProdutos; i++) {
        ImprimeProduto(estabelecimento->produtos[i]);
        printf(";%.2f%%\n", 100*GetQuantidadeVendidaProduto(estabelecimento->produtos[i])*GetPrecoProduto(estabelecimento->produtos[i])/estabelecimento->totalVendido);
    }
}
