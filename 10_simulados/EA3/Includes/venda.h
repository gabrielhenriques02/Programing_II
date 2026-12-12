#ifndef _VENDA_H
#define _VENDA_H

/*
 * TAD Venda (anúncio de venda de produto)
 * ---------------------------------------
 * Representa um anúncio classificado de VENDA de um produto. 
 */

// Quantidade MÁXIMA de caracteres úteis de cada campo (contando o '\0').
#define TAM_ANUNCIANTE_VENDA 101
#define TAM_TELEFONE_VENDA   21
#define TAM_PRODUTO_VENDA    51
#define TAM_DESCRICAO_VENDA  201

typedef struct Venda Venda;

/**
 * @brief   Cria um anúncio de venda com os dados informados.
 *
 * Aloca dinamicamente uma Venda e copia as strings recebidas para dentro dela; 
 * 
 * @param anunciante Nome do anunciante.
 * @param telefone   Telefone de contato.
 * @param produto    Nome do produto anunciado.
 * @param descricao  Descrição do produto.
 *
 * @return  Ponteiro para a Venda criada. 
 */
Venda *criaVenda(char *anunciante, char *telefone, char *produto, char *descricao);

/**
 * @brief   Lê da entrada padrão os dados de um anúncio de venda e o cria.
 *
 * Lê exatamente 4 linhas, NESTA ORDEM:
 *   1. nome do anunciante
 *   2. telefone de contato
 *   3. nome do produto
 *   4. descrição
 * Cada campo ocupa uma linha inteira (pode conter espaços) e a quebra de linha ao
 * final de cada um é consumida. A linha com a palavra VENDA já foi lida por quem
 * chama esta função.
 *
 * @return  Ponteiro para a Venda criada (mesma posse de criaVenda).
 */
Venda *leVenda();

/**
 * @brief   Calcula o valor cobrado pelo anúncio de venda de acordo com a descrição.
 *
 * @param dado            Ponteiro genérico para uma Venda.
 * @param precoCaractere  Preço, em reais, de cada caractere.
 *
 * @return  Valor (float) do anúncio.
 */
float calculaValorVenda(void *dado, float precoCaractere);

/**
 * @brief   Publica (imprime na saída padrão) o anúncio de venda.
 *
 * Formato EXATO (cada linha terminada por '\n'; <campo> é o valor armazenado):
 *
 *   == VENDA ==
 *   PRODUTO: <produto>
 *   DESCRICAO: <descricao>
 *   ANUNCIANTE: <anunciante>
 *   CONTATO: <telefone>
 *   ===========
 *
 * (a última linha tem exatamente 11 caracteres '=').
 *
 * @param dado Ponteiro genérico para uma Venda. 
 */
void publicaVenda(void *dado);

/**
 * @brief   Libera a memória de um anúncio de venda.
 *
 * @param dado Ponteiro genérico para uma Venda. 
 */
void desalocaVenda(void *dado);

#endif
