#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produto.h"

struct Produto {
    char nome[50];
    int codProduto;
    float preco;
    int qtdVendida;
};

/**
 * @brief Função para criar um novo produto.
 * @param codigo O código do produto.
 * @param nome O nome do produto.
 * @param preco O preço do produto.
 * @param quantidadeVendida A quantidade vendida do produto.
 * @return Um ponteiro para o produto recém-criado. Se houver erro na alocação de memória, a função aborta o programa.
 */
tProduto *CriaProduto(int codigo, char *nome, float preco, int quantidadeVendida) {
    tProduto *p = (tProduto *) calloc(1, sizeof(tProduto));
    if (p != NULL) {
        strcpy(p->nome, nome);
        p->codProduto = codigo;
        p->preco = preco;
        p->qtdVendida = quantidadeVendida;
        return p;
    }
    else {
        exit(1);
    }
}

/**
 * @brief Função para destruir um produto.
 * @param produto Um ponteiro para o produto a ser destruído.
 */
void DestroiProduto(tProduto *produto) {
    free(produto);
}

/**
 * @brief Função para ler um produto de um arquivo binário.
 * @param arquivo O arquivo de onde o produto será lido.
 * Formato do arquivo: 
 * Código (int) 
 * Nome (string) 
 * Preço (float) 
 * Quantidade vendida (int).
 * @return Um ponteiro para o produto lido.
 */
tProduto *LeProduto(FILE *arquivo) {
    int bytesLidos = 2;
    char nome[50];
    int codProduto;
    float preco;
    int qtdVendida;
    bytesLidos += fread(&codProduto, 1, sizeof(codProduto), arquivo);
    bytesLidos += fread(nome, 1, sizeof(nome), arquivo);
    bytesLidos += fread(&preco, 1, sizeof(preco), arquivo);
    bytesLidos += fread(&qtdVendida, 1, sizeof(qtdVendida), arquivo);
    if (bytesLidos == sizeof(tProduto)) {
        tProduto *p = CriaProduto(codProduto, nome, preco, qtdVendida);
        return p;
    }
    else {
        printf("ERRO: leitura errada do produto.\n");
        exit(1);
    }
}

/**
 * @brief Função para imprimir um produto no formato "Codigo;Nome;R$ Preco;Quantidade vendida" (preço com duas casas decimais),
 * sem imprimir quebra de linha ao final.
 * @param produto Um ponteiro para o produto a ser impresso.
 */
void ImprimeProduto(tProduto *produto) {
    printf("%d;%s;R$ %.2f;%d",produto->codProduto, produto->nome, produto->preco, produto->qtdVendida);
}

/**
 * @brief Função para obter a quantidade vendida de um produto.
 * @param produto Um ponteiro para o produto.
 * @return A quantidade vendida do produto.
 */
int GetQuantidadeVendidaProduto(tProduto *produto) {
    return produto->qtdVendida;
}

/**
 * @brief Função para obter o preço de um produto.
 * @param produto Um ponteiro para o produto.
 * @return O preço do produto.
*/
float GetPrecoProduto(tProduto *produto) {
    return produto->preco;
}