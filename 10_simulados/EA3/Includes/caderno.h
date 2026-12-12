#ifndef _CADERNO_H
#define _CADERNO_H

#include "anuncio.h"

/*
 * TAD Caderno (caderno de classificados)
 * --------------------------------------
 * Representa o caderno de classificados de uma edição do jornal: uma coleção de
 * anúncios GENÉRICOS (Anuncio *), mantidos na ordem em que foram inseridos.
 *
 * O caderno não conhece os tipos concretos de anúncio (venda, emprego, aluguel...):
 * ele manipula apenas Anuncio *, por meio das funções de anuncio.h.
 */

typedef struct Caderno Caderno;

/**
 * @brief   Cria um caderno de classificados vazio.
 *
 * @return  Ponteiro para o Caderno criado, com zero anúncios.
 */
Caderno *criaCaderno();

/**
 * @brief   Libera o caderno e TODOS os anúncios nele contidos.
 *
 * Desaloca cada anúncio com desalocaAnuncio (o que também libera o dado concreto
 * de cada um), depois libera o vetor de anúncios (se existir) e, por fim, a
 * própria estrutura do caderno.
 *
 * @param caderno Caderno a ser desalocado.
 */
void desalocaCaderno(Caderno *caderno);

/**
 * @brief   Insere um novo anúncio no FINAL do caderno.
 *
 * @param caderno       Caderno onde o anúncio será inserido.
 * @param dado          Ponteiro genérico para o dado concreto do
 *                      anúncio (ex.: Venda *), alocado
 *                      dinamicamente.
 * @param publica       Função que publica esse dado.
 * @param calculaValor  Função que calcula o valor desse dado.
 * @param desaloca      Função que libera esse dado.
 */
void insereAnuncioCaderno(Caderno *caderno, void *dado, func_ptr_publica publica,
                          func_ptr_calculaValor calculaValor, func_ptr_desaloca desaloca);

/**
 * @brief   Retorna a quantidade de anúncios atualmente no caderno.
 *
 * @param caderno Caderno a consultar.
 *
 * @return  Número de anúncios inseridos até o momento (0 se o caderno estiver
 *          vazio). 
 */
int quantidadeAnunciosCaderno(Caderno *caderno);

/**
 * @brief   Calcula o faturamento total do caderno, isto é, a soma dos valores de
 *          todos os seus anúncios.
 *
 * @param caderno         Caderno a consultar.
 * @param precoCaractere  Preço, em reais, de cada caractere publicado.
 *
 * @return  Soma dos valores de todos os anúncios; 0 se o caderno estiver vazio. 
 */
float faturamentoTotalCaderno(Caderno *caderno, float precoCaractere);

/**
 * @brief   Publica (imprime) todos os anúncios do caderno, na ordem de inserção.
 *
 * Se o caderno estiver vazio, nada é impresso.
 *
 * @param caderno Caderno a publicar. 
 */
void publicaCaderno(Caderno *caderno);

#endif
