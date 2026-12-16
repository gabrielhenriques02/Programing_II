#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estacao.h"
#include "carregador.h"
#include "veiculo.h"

/**
 * Insere o carregador na estação cujo código é igual ao código de estação do carregador.
 * Se a estação não for encontrada, o carregador é liberado.
 *
 * @param ests     Array de ponteiros para as estações cadastradas.
 * @param tamEsts  Quantidade de estações no array.
 * @param car      Ponteiro para o Carregador a inserir (não-nulo).
 */
void insereCarregadorEstacoes(Estacao **ests, int tamEsts, Carregador *car) {
    int encontrouEst = 0;
    for (int i = 0; i < tamEsts; i++) {
        if (strcmp(obtemCodigoEstacao(ests[i]), obtemCodEstacaoCarregador(car)) == 0) {
            encontrouEst = 1;
            adicionaCarregadorEstacao(ests[i], car);
        }
    }
    if (encontrouEst != 1) {
        liberaCarregador(car);
    } 
}

/**
 * Busca um veículo pela placa.
 *
 * @param veis     Array de ponteiros para os veículos cadastrados.
 * @param tamVeis  Quantidade de veículos no array.
 * @param placa    Placa do veículo procurado.
 * @return         Ponteiro para o Veiculo encontrado; NULL caso não exista.
 */
Veiculo *buscaVeiculo(Veiculo **veis, int tamVeis, char *placa) {
    int encontrouVeic = 0;
    int indexVeic = -1;
    for (int i = 0; i < tamVeis; i++) {
        if (strcmp(obtemPlacaVeiculo(veis[i]), placa) == 0) {
            encontrouVeic = 1;
            indexVeic = i;
        }
    }
    if (encontrouVeic == 1) {
        return veis[indexVeic];
    }
    else {
        return NULL;
    }
}

/**
 * Busca um carregador pelo identificador em todas as estações.
 *
 * @param ests     Array de ponteiros para as estações cadastradas.
 * @param tamEsts  Quantidade de estações no array.
 * @param id       Identificador do carregador procurado.
 * @return         Ponteiro para o Carregador encontrado; NULL caso não exista.
 */
Carregador *buscaCarregador(Estacao **ests, int tamEsts, char *id) {
    int encontrouCar = 0;
    int indexCar = -1;
    for (int i = 0; i < tamEsts; i++) {
        
        if (buscaCarregadorEstacao(ests[i], id) != NULL) {
            encontrouCar = 1;
            indexCar = i;
        }
    }
    if (encontrouCar == 1) {
        return buscaCarregadorEstacao(ests[indexCar], id); //nao sei se isso aqui ta legal
    }
    else {
        return NULL;
    }
}

/**
 * Lê da entrada padrão a placa do veículo e o identificador do carregador
 * (uma informação por linha) e realiza a recarga.
 * Se o veículo ou o carregador não existirem, a recarga é ignorada.
 *
 * @param ests     Array de ponteiros para as estações cadastradas.
 * @param tamEsts  Quantidade de estações no array.
 * @param veis     Array de ponteiros para os veículos cadastrados.
 * @param tamVeis  Quantidade de veículos no array.
 */
void realizaRecarga(Estacao **ests, int tamEsts, Veiculo **veis, int tamVeis) {
    char placa[MAX_PLACA_VEI];
    char idCar[MAX_ID_CAR];
    scanf("%[^\n]\n", placa);
    scanf("%[^\n]\n", idCar);
    if (buscaCarregador(ests, tamEsts, idCar) != NULL && buscaVeiculo(veis, tamVeis, placa) != NULL) {
        realizaRecargaCarregador(buscaCarregador(ests, tamEsts, idCar), buscaVeiculo(veis, tamVeis, placa));
    }
}