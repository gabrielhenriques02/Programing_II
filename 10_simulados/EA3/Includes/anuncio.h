#ifndef _ANUNCIO_H
#define _ANUNCIO_H

/*
 * TAD Anuncio (anúncio GENÉRICO)
 * ------------------------------
 * Representa um anúncio qualquer do caderno de classificados, sem saber qual é o
 * seu tipo concreto (venda, emprego, aluguel ou qualquer tipo criado no futuro).
 *
 * Todas as operações deste TAD apenas DELEGAM para a função correspondente,
 * repassando o dado genérico. Dessa forma, para incluir um novo tipo de anúncio no
 * sistema basta criar um novo TAD com funções compatíveis com os tipos de ponteiro
 * para função abaixo; este TAD não precisa ser alterado.
 *
 */

typedef struct Anuncio Anuncio;

/**
 * @brief      Tipo "ponteiro para função" que publica (imprime) um dado de anúncio.
 *
 * @param dado Ponteiro genérico para o dado concreto do anúncio.
 *                        A função recebe void * e deve convertê-lo para o tipo
 *                        concreto correto (ex.: Venda *).
 */
typedef void (*func_ptr_publica)(void *dado);

/**
 * @brief   Tipo "ponteiro para função" que calcula o valor cobrado por um dado de
 *          anúncio.
 *
 * @param dado            Ponteiro genérico para o dado concreto.
 * @param precoCaractere  Preço, em reais, de cada caractere publicado.
 *
 * @return  Valor (em reais) cobrado pelo anúncio. 
 */
typedef float (*func_ptr_calculaValor)(void *dado, float precoCaractere);

/**
 * @brief   Tipo "ponteiro para função" que libera a memória de um dado de anúncio.
 *
 * @param dado Ponteiro genérico para o dado concreto a ser liberado. 
 */
typedef void (*func_ptr_desaloca)(void *dado);

/**
 * @brief   Cria um anúncio genérico que encapsula um dado concreto e as funções
 *          que operam sobre ele.
 *
 * @param dado          Ponteiro genérico para o dado concreto do anúncio
 *                      (ex.: Venda *), já alocado dinamicamente.
 * @param publica       Função que publica (imprime) esse dado.
 * @param calculaValor  Função que calcula o valor cobrado por esse dado.
 * @param desaloca      Função que libera a memória desse dado.
 *
 * @return  Ponteiro para o Anuncio criado.
 */
Anuncio *criaAnuncio(void *dado, func_ptr_publica publica,
                     func_ptr_calculaValor calculaValor, func_ptr_desaloca desaloca);

/**
 * @brief   Publica (imprime na saída padrão) o anúncio.
 *
 * Apenas chama a função de publicação armazenada, passando o dado genérico.
 *
 * @param anuncio Anúncio a ser publicado. 
 */
void publicaAnuncio(Anuncio *anuncio);

/**
 * @brief   Calcula o valor cobrado pelo anúncio.
 *
 * Apenas chama a função de cálculo armazenada, passando o dado genérico e o preço
 * por caractere, e retorna exatamente o valor que ela retornar.
 *
 * @param anuncio         Anúncio cujo valor será calculado.
 * @param precoCaractere  Preço, em reais, de cada caractere publicado.
 *
 * @return  Valor (em reais) cobrado pelo anúncio.
 */
float calculaValorAnuncio(Anuncio *anuncio, float precoCaractere);

/**
 * @brief   Libera toda a memória associada ao anúncio, inclusive o dado concreto.
 *
 * Primeiro chama a função de desalocação armazenada, passando o dado genérico, e
 * depois libera a própria estrutura do Anuncio.
 *
 * @param anuncio Anúncio a ser desalocado.
 */
void desalocaAnuncio(Anuncio *anuncio);

#endif
