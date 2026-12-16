#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "veiculo.h"
#include "carregador.h"
#include "estacao.h"
#include "utils.h"

int main() {
    Estacao **ests = NULL;
    int tamEsts = 0;
    Veiculo **veis = NULL;
    int tamVeis = 0;

    while (1) {
        char opt[50];
        scanf("%[^\n]\n", opt);

        if (strcmp(opt, "E") == 0) {
            ests = (Estacao **) realloc(ests, (tamEsts + 1)*sizeof(Estacao *));
            Estacao *e = lerEstacao();
            ests[tamEsts] = e;
            tamEsts++;
        }
        else if (strcmp(opt, "C") == 0) {
            Carregador *c = lerCarregador();
            insereCarregadorEstacoes(ests, tamEsts, c);
        }
        else if (strcmp(opt, "V") == 0) {
            Veiculo *v = lerVeiculo();
            veis = (Veiculo **) realloc(veis, (tamVeis + 1)*sizeof(Veiculo *));
            veis[tamVeis] = v;
            tamVeis++;
        }
        else if (strcmp(opt, "R") == 0) {
            realizaRecarga(ests, tamEsts, veis, tamVeis);
        }
        else if (strcmp(opt, "F") == 0) {
            char rel[50];
            if (scanf("%[^\n]\n", rel) == 1) {
                int carTotais = 0;
                int recTotais = 0;
                int recComplTotais = 0;
                int enerTotal = 0;
                int faturTotal = 0;
                printf("TOTAL ESTACOES: %d\n", tamEsts);

                for (int i = 0; i < tamEsts; i++) {
                    carTotais += obtemNumCarregadoresEstacao(ests[i]);
                    recTotais += qtdRecargasEstacao(ests[i]);
                    recComplTotais += qtdRecargasCompletasEstacao(ests[i]);
                    enerTotal += calculaEnergiaEstacao(ests[i]);
                    faturTotal += calculaFaturamentoEstacao(ests[i]);
                }
                printf("TOTAL CARREGADORES: %d\n", carTotais);
                printf("TOTAL RECARGAS: %d\n", recTotais);
                printf("RECARGAS COMPLETAS: %d\n", recComplTotais);
                printf("ENERGIA TOTAL (KWH): %d\n", enerTotal);
                printf("FATURAMENTO TOTAL (R$): %d\n", faturTotal);
                if (strcmp(rel, "COMPLETO") == 0) {
                    printf("LISTA DE FATURAMENTO:\n");
                    for (int i = 0; i < tamEsts; i++) {
                        imprimeFaturamentoEstacao(ests[i]);
                    }
                }
            }

            break;
        }
    }

    for (int i = 0; i < tamEsts; i++) {
        liberaEstacao(ests[i]);
    }
    free(ests);
    for (int i = 0; i < tamVeis; i++) {
        liberaVeiculo(veis[i]);
    }
    free(veis);

    return 0;
}