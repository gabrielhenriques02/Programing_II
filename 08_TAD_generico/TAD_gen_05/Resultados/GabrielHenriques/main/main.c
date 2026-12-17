#include <stdio.h>
#include <stdlib.h>
#include "tarefaimprime.h"
#include "tarefamultiplica.h"
#include "tarefasoma.h"
#include "agendatarefas.h"

int main () {
    printf("Digite o numero de tarefas: \n");
    int qtdOp;
    scanf("%d\n", &qtdOp);

    tAgendaTarefas *a = CriaAgendaDeTarefas(qtdOp);

    while (qtdOp > 0) {
        int prioridade;
        char op;
        scanf("%d %c ", &prioridade, &op);
        if (!(op == 'I' || op == 'M' || op == 'S')) {
            char msg[100];
            scanf("%[^\n]\n", msg);
            printf("Digite um tipo de tarefa suportado (I/S/M))\n");
            qtdOp++;
        }
        else if (op == 'I') {
            char msg[100];
            scanf("%[^\n]\n", msg);
            tImpr *imp = CriaTarefaImprimir(msg);
            CadastraTarefaNaAgenda(a, prioridade, imp, ExecutaTarefaImprimir, DestroiTarefaImprimir);
        }
        else if (op == 'M') {
            float n1, n2;
            scanf("%f %f\n", &n1, &n2);
            tMult *m = CriaTarefaMultiplicar(n1, n2);
            CadastraTarefaNaAgenda(a, prioridade, m, ExecutaTarefaMultiplicar, DestroiTarefaMultiplicar);
        }
        else if (op == 'S') {
            float n1, n2;
            scanf("%f %f\n", &n1, &n2);
            tSoma *s = CriaTarefaSoma(n1, n2);
            CadastraTarefaNaAgenda(a, prioridade, s, ExecutaTarefaSoma, DestroiTarefaSoma);
        }
        qtdOp--;
    }

    ExecutarTarefasDaAgenda(a);
    DestroiAgendaDeTarefas(a);
}