#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "professor.h"

struct Professor {
    char nome[50];
    char dataNascimento[12];
    char departamento[50];
};

/**
 * @brief Cria um novo professor.
 * @param nome Nome do professor.
 * @param dataNascimento Data de nascimento do professor.
 * @param departamento Departamento do professor.
 * @return Um ponteiro para a estrutura do professor criada. Caso a alocação falhe, a função termina o programa.
 */
tProfessor *CriaProfessor(char *nome, char *dataNascimento, char *departamento) {
    tProfessor *p = (tProfessor *) calloc(1, sizeof(tProfessor));
    strcpy(p->nome, nome);
    strcpy(p->dataNascimento, dataNascimento);
    strcpy(p->departamento, departamento);
    return p;
}

/**
 * @brief Destroi um professor.
 * @param prof Ponteiro para a estrutura do professor a ser destruída.
 */
void DestroiProfessor(tProfessor *prof) {
    free(prof);
}

/**
 * @brief Lê um professor da entrada padrão. Cada dado vem em uma linha própria, na ordem: nome, data de nascimento
 * e departamento.
 * @return Um ponteiro para a estrutura do professor lida.
 */
tProfessor *LeProfessor() {
    char nome[50];
    char dataNascimento[12];
    char departamento[50];
    scanf(" %[^\n]\n", nome);
    scanf(" %[^\n]\n", dataNascimento);
    scanf(" %[^\n]\n", departamento);
    tProfessor *p = CriaProfessor(nome, dataNascimento, departamento);
    return p;
}

/**
 * @brief Compara o nome de dois professores.
 * @param prof1 Ponteiro para a estrutura do primeiro professor.
 * @param prof2 Ponteiro para a estrutura do segundo professor.
 * @return Um inteiro indicando o resultado da comparação, conforme a função strcmp.
 */
int ComparaNomeProfessor(tProfessor *prof1, tProfessor *prof2) {
    return strcmp(prof1->nome, prof2->nome);
}

/**
 * @brief Salva um professor em um arquivo binário.
 * @param prof Ponteiro para a estrutura do professor a ser salva.
 * @param file Ponteiro para o arquivo onde o professor será salvo.
 * @return Um inteiro indicando o número de bytes salvos deste professor.
 */
int SalvaProfessor(tProfessor *prof, FILE *file) {
    int qtdBytes = 0;
    qtdBytes += fwrite(prof->nome, 1, 50, file);
    qtdBytes += fwrite(prof->dataNascimento, 1, 12, file);
    qtdBytes += fwrite(prof->departamento, 1, 50, file);
    return qtdBytes;
}

/**
 * @brief Carrega um professor de um arquivo binário, na mesma ordem e com os mesmos tamanhos gravados por SalvaProfessor.
 * @param prof Ponteiro para a estrutura do professor a ser carregada.
 * @param file Ponteiro para o arquivo de onde o professor será carregado.
 * @return Um inteiro indicando o número de bytes lidos deste professor (retorno de cada fread multiplicado pelo tamanho do elemento lido).
 */
int CarregaProfessor(tProfessor *prof, FILE *file) {
    int qtdBytes = 0;
    qtdBytes += fread(prof->nome, 1, 50, file);
    qtdBytes += fread(prof->dataNascimento, 1, 12, file);
    qtdBytes += fread(prof->departamento, 1, 50, file);
    return qtdBytes;
}

/**
 * @brief Imprime o nome de um professor.
 * @param prof Ponteiro para a estrutura do professor cujo nome será impresso.
 */
void ImprimeNomeProfessor(tProfessor *prof) {
    printf("%s\n", prof->nome);
}