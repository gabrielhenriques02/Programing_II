#include <stdio.h>
#include <stdlib.h>
#include "agendatarefas.h"

typedef struct item tItem;
typedef void (*func_ptr_executa)(void *);
typedef void (*func_ptr_destroi)(void *);
tItem* criaItem(int prioridade, void *tarefa, void (*executa)(void*), void (*destroi)(void*));
int comparaPrioridade(const void *item1, const void *item2);

struct agendatarefas {
    tItem **tarefas;
    int numElem;
    int maxElem;
};

struct item {
    int prioridade;
    void *tarefa;
    func_ptr_executa executa;
    func_ptr_destroi destroi;
};

/**
 * @brief Cria uma variável para um tipo genérico que representa uma Agenda de Tarefas
 *
 * @param numElem A quantidade de tarefas que serão armazenadas no agendador
 *
 * @return Um ponteiro para a agenda de tarefas
 */
tAgendaTarefas* CriaAgendaDeTarefas(int numElem) {
    tAgendaTarefas *a = (tAgendaTarefas *) calloc(1, sizeof(tAgendaTarefas));
    a->maxElem = numElem;
    a->numElem = 0;
    a->tarefas = (tItem **) calloc(a->maxElem, sizeof(tItem *));
    return a;
}

/**
 * @brief Destroi a agenda de tarefas (libera a memória)
 *
 * @param tar - A agenda que terá seu conteúdo liberado/destruído
 */
void DestroiAgendaDeTarefas(tAgendaTarefas* tar) {
    for (int i = 0; i < tar->numElem; i++) {
        tar->tarefas[i]->destroi(tar->tarefas[i]->tarefa);
        free(tar->tarefas[i]);
    }
    free(tar->tarefas);
    free(tar);
    
}

/**
 * @brief Cadastra uma tarefa em um agendador de tarefas
 *
 * @param tar - Pointeiro para a agenda de tarefas
 * @param prioridade - Prioridade de execução da nova tarefa
 * @param tarefa - Ponteiro para nova tarefa a ser executada
 * @param executa - Ponteiro para função (callback) que será chamada quando for a hora de executar a tarefa
 * @param destroi - Ponteiro para função (callback) que será chamada quando for a hora de destruir a tarefa (liberar a memória)
 *
 */
void CadastraTarefaNaAgenda(tAgendaTarefas* tar, int prioridade, void *tarefa, void (*executa)(void*), void (*destroi)(void*) ) {
    tItem *i = criaItem(prioridade, tarefa, executa, destroi);
    tar->tarefas[tar->numElem] = i;
    tar->numElem++;
}  

/**
 * @brief Executa as tarefas que estão salvas na agenda de tarefas passada como parâmetro.
 *
 * @param tar Agenda de tarefas
 *
 */
void ExecutarTarefasDaAgenda(tAgendaTarefas* tar) {
    qsort(tar->tarefas, tar->numElem, sizeof(tItem *), comparaPrioridade);
    for (int i = 0; i < tar->numElem; i++) {
        tar->tarefas[i]->executa(tar->tarefas[i]->tarefa);
    }
}

tItem* criaItem(int prioridade, void *tarefa, void (*executa)(void*), void (*destroi)(void*)) {
    tItem *i = (tItem *) calloc(1, sizeof(tItem));
    i->prioridade = prioridade;
    i->tarefa = tarefa;
    i->executa = executa;
    i->destroi = destroi;
    return i;
}

int comparaPrioridade(const void *item1, const void *item2) {
    tItem *i1 = *(tItem **) item1;
    tItem *i2 = *(tItem **) item2;
    return i2->prioridade - i1->prioridade;
}