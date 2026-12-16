#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estacao.h"

struct Estacao {
    char nome[MAX_NOME_EST];
    char codigo[MAX_COD_EST];
    char cidade[MAX_CIDADE_EST];
    char aberta24h;
    Carregador **carregadores;
    int qtdCarregadores;
    int faturamento;
    int energia;
};

/**
 * Cria uma estação sem carregadores.
 * Aloca dinamicamente a Estacao, copia as strings recebidas.
 *
 * @param nome      Nome da estação
 * @param codigo    Código único da estação
 * @param cidade    Cidade da estação
 * @param aberta24h 'S' se a estação funciona 24 horas; 'N' caso contrário.
 *
 * @return  Ponteiro para a Estacao criada;
 */
Estacao *criaEstacao(char *nome, char *codigo, char *cidade, char aberta24h) {
    Estacao *e = (Estacao *) calloc(1, sizeof(Estacao));
    strcpy(e->nome, nome);
    strcpy(e->codigo, codigo);
    strcpy(e->cidade, cidade);
    e->aberta24h = aberta24h;
    e->carregadores = NULL;
    e->qtdCarregadores = 0;
    e->faturamento = 0;
    e->energia = 0;
    return e;
}

/**
 * Lê os dados de uma estação da entrada padrão e cria a Estacao.
 * Lê, na ordem descrita no padrão de entrada, 
 * uma informação por linha (consumindo o '\n' de cada linha):
 * 
 * Dica: para facilitar a sua vida...
 *  scanf("%[^\n]\n", nome);
 *  scanf("%[^\n]\n", codigo);
 *  scanf("%[^\n]\n", cidade);
 *  scanf("%c\n", &aberta24h);
 *
 * @return  Ponteiro para a Estacao lida
 */
Estacao *lerEstacao() {
    char nome[MAX_NOME_EST];
    char codigo[MAX_COD_EST];
    char cidade[MAX_CIDADE_EST];
    char aberta24h;
    scanf("%[^\n]\n", nome);
    scanf("%[^\n]\n", codigo);
    scanf("%[^\n]\n", cidade);
    scanf("%c\n", &aberta24h);
    Estacao *c = criaEstacao(nome, codigo, cidade, aberta24h);
    return c;
}

/**
 * Adiciona um carregador ao final da lista de carregadores da estação.
 * Realiza todo o gerenciamento de memória necessário para manter a lista de carregadores.
 * Incluindo alocação, realocação, liberação de memória e quantidade de itens.  
 *
 * Importante: a função NÃO verifica se o código de estação do carregador coincide
 *          com o da estação; essa verificação é responsabilidade do chamador da função.
 * 
 * @param e  Ponteiro para a Estação que receberá o carregador (não-nulo).
 * @param c  Ponteiro para o Carregador a adicionar (não-nulo). A estação passa
 *                            a ser dona do ponteiro e o liberará em liberaEstacao(). 
 */
void adicionaCarregadorEstacao(Estacao *e, Carregador *c) {
    e->carregadores = (Carregador **) realloc(e->carregadores, (e->qtdCarregadores + 1) * sizeof(Carregador *));
    e->carregadores[e->qtdCarregadores] = c;
    e->qtdCarregadores++;
}

/**
 * Retorna o código da estação.
 *
 * @param e  Ponteiro para a Estação a consultar (não-nulo).
 * @return   Ponteiro para a string INTERNA com o código. 
 */
char *obtemCodigoEstacao(Estacao *e) {
    return e->codigo;
}

/**
 * Retorna quantos carregadores foram adicionados à estação.
 *
 * @param e  Ponteiro para a Estação a consultar (não-nulo).
 * @return   Valor de nCarregadores (>= 0). 
 */
int obtemNumCarregadoresEstacao(Estacao *e) {
    return e->qtdCarregadores;
}

/**
 * Procura, entre os carregadores da estação, aquele com o identificador dado.
 *
 * @param e   Ponteiro para a Estação onde procurar (não-nulo).
 * @param id  String com o identificador do carregador procurado.
 *
 * @return  Ponteiro para o Carregador da lista cujo identificador é igual a id;
 *          NULL se nenhum carregador da estação tiver esse identificador. 
 */
Carregador *buscaCarregadorEstacao(Estacao *e, char *id) {
    int encontrouCarregador = 0;
    int indexCarregador = -1;

    for (int i = 0; i < e->qtdCarregadores; i++) {

        if (strcmp(obtemIdCarregador(e->carregadores[i]), id) == 0) {
            encontrouCarregador = 1;
            indexCarregador = i;
        }

    }

    if (encontrouCarregador == 1) {
        return e->carregadores[indexCarregador];
    }
    else {
        return NULL;
    }
}

/**
 * Soma a quantidade de recargas realizadas nos carregadores da estação.
 * 
 * @param e  Ponteiro para a Estação a consultar (não-nulo).
 * @return   Soma total de recargas considerando todos os carregadores da estação (>= 0).
 */
int qtdRecargasEstacao(Estacao *e) {
    int totalRecargas = 0;

    for (int i = 0; i < e->qtdCarregadores; i++) {
        totalRecargas += obtemNumRecargasCarregador(e->carregadores[i]);
    }

    return totalRecargas;
}

/**
 * Soma a quantidade de recargas completas nos carregadores da estação.
 * 
 * @param e  Ponteiro para a Estação a consultar (não-nulo).
 * @return   Soma total de recargas completas considerando todos os carregadores da estação (>= 0). 
 */
int qtdRecargasCompletasEstacao(Estacao *e) {
    int totalRecargasCompletas = 0;

    for (int i = 0; i < e->qtdCarregadores; i++) {
        totalRecargasCompletas += obtemNumRecargasCompletasCarregador(e->carregadores[i]);
    }

    return totalRecargasCompletas;
}

/**
 * Soma a energia entregue (kWh) por todos os carregadores da estação.
 * 
 * @param e  Ponteiro para a Estação a consultar (não-nulo).
 * @return   Soma total de energia considerando todos os carregadores da estação (>= 0). 
 */
int calculaEnergiaEstacao(Estacao *e) {
    //int totalEnergia = 0;
    e->energia = 0;

    for (int i = 0; i < e->qtdCarregadores; i++) {
        e->energia += obtemEnergiaCarregador(e->carregadores[i]);
    }

    return e->energia;
}

/**
 * Soma o faturamento (R$) de todos os carregadores da estação.
 * @param e  Ponteiro para a Estação a consultar (não-nulo).
 * @return   Soma total de faturamento considerando todos os carregadores da estação (>= 0). 
 */
int calculaFaturamentoEstacao(Estacao *e) {
    //int totalFaturamento;
    e->faturamento = 0;

    for (int i = 0; i < e->qtdCarregadores; i++) {
        e->faturamento += obtemFaturamentoCarregador(e->carregadores[i]);
    }

    return e->faturamento;
}

/**
 * Imprime o bloco de faturamento da estação no relatório COMPLETO
 * de acordo com o padrão de saída, por exemplo:
 * - ELETROPOSTO PRAIA DO CANTO: R$ 234
 *  -- C1: R$ 47
 *  -- C3: R$ 187
 *
 *  - RECARGA RAPIDA SUL: R$ 24
 *  -- C7: R$ 24
 *
 * @param e  Ponteiro para a Estação a imprimir (não-nulo). 
 */
void imprimeFaturamentoEstacao(Estacao *e) {
    if (e->qtdCarregadores > 0) {
        printf("- %s: R$ %d\n", e->nome, calculaFaturamentoEstacao(e));
        for (int i = 0; i < e->qtdCarregadores; i++) {
                    
            imprimeFaturamentoCarregador(e->carregadores[i]);  
        }
        printf("\n");
    }
}

/**
 * Libera toda a memória da estação, incluindo todos os carregadores adicionados a ela.
 * 
 * @param e  Ponteiro para a Estação a liberar
 */
void liberaEstacao(Estacao *e) {
    for (int i = 0; i < e->qtdCarregadores; i++) {
        liberaCarregador(e->carregadores[i]);
    }
    free(e->carregadores);
    free(e);
}