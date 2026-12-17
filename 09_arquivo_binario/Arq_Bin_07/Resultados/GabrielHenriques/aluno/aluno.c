#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"

struct Aluno {
    char nome[50];
    char dataNascimento[12];
    char curso[50];
    float prctConclusao;
    float cfRendimento;
};

/**
 * @brief Cria um novo aluno.
 * @param nome Nome do aluno.
 * @param dataNascimento Data de nascimento do aluno.
 * @param curso Curso do aluno.
 * @param prctConclusao Percentual de conclusão do curso.
 * @param cfRendimento Coeficiente de rendimento do aluno.
 * @return Um ponteiro para a estrutura do aluno criada. Caso a alocação falhe, a função termina o programa.
 */
tAluno *CriaAluno(char *nome, char *dataNascimento, char *curso, float prctConclusao, float cfRendimento) {
    tAluno *a = (tAluno *) calloc(1, sizeof(tAluno));
    strcpy(a->nome, nome);
    strcpy(a->dataNascimento, dataNascimento);
    strcpy(a->curso, curso);
    a->prctConclusao = prctConclusao;
    a->cfRendimento = cfRendimento;
    return a;
}

/**
 * @brief Destroi um aluno.
 * @param aluno Ponteiro para a estrutura do aluno a ser destruída.
 */
void DestroiAluno(tAluno *aluno) {
    free(aluno);
}

/**
 * @brief Lê um aluno da entrada padrão.
 * @return Um ponteiro para a estrutura do aluno lida.
 */
tAluno *LeAluno() {
    char nome[50];
    char dataNascimento[12];
    char curso[50];
    float prctConclusao;
    float cfRendimento;
    scanf(" %[^\n]\n", nome);
    scanf(" %[^\n]\n", dataNascimento);
    scanf(" %[^\n]\n", curso);
    scanf(" %f\n", &prctConclusao);
    scanf(" %f\n", &cfRendimento);
    tAluno *a = CriaAluno(nome, dataNascimento, curso, prctConclusao, cfRendimento);
    return a;
}

/**
 * @brief Compara o nome de dois alunos.
 * @param aluno1 Ponteiro para a estrutura do primeiro aluno.
 * @param aluno2 Ponteiro para a estrutura do segundo aluno.
 * @return Um inteiro indicando o resultado da comparação, conforme a função strcmp.
 */
int ComparaNomeAluno(tAluno *aluno1, tAluno *aluno2) {
    return strcmp(aluno1->nome, aluno2->nome);
}

/**
 * @brief Salva um aluno em um arquivo binário.
 * @param aluno Ponteiro para a estrutura do aluno a ser salva.
 * @param file Ponteiro para o arquivo onde o aluno será salvo.
 * @return Um inteiro indicando o número de bytes salvos deste aluno.
 */
int SalvaAluno(tAluno *aluno, FILE *file) {
    int qtdBytes = 0;
    qtdBytes += fwrite(aluno->nome, 1, 50, file);
    qtdBytes += fwrite(aluno->dataNascimento, 1, 12, file);
    qtdBytes += fwrite(aluno->curso, 1, 50, file);
    qtdBytes += fwrite(&aluno->prctConclusao, 1, sizeof(float), file);
    qtdBytes += fwrite(&aluno->cfRendimento, 1, sizeof(float), file);
    return qtdBytes;
}

/**
 * @brief Carrega um aluno de um arquivo binário, na mesma ordem e com os mesmos tamanhos gravados por SalvaAluno.
 * @param aluno Ponteiro para a estrutura do aluno a ser carregada.
 * @param file Ponteiro para o arquivo de onde o aluno será carregado.
 * @return Um inteiro indicando o número de bytes lidos deste aluno.
 */
int CarregaAluno(tAluno *aluno, FILE *file) {
    int qtdBytes = 0;
    qtdBytes += fread(aluno->nome, 1, 50, file);
    qtdBytes += fread(aluno->dataNascimento, 1, 12, file);
    qtdBytes += fread(aluno->curso, 1, 50, file);
    qtdBytes += fread(&aluno->prctConclusao, 1, sizeof(float), file);
    qtdBytes += fread(&aluno->cfRendimento, 1, sizeof(float), file);
    return qtdBytes;
}

/**
 * @brief Imprime o nome de um aluno na saída padrão.
 * @param aluno Ponteiro para a estrutura do aluno cujo nome será impresso.
 */
void ImprimeNomeAluno(tAluno *aluno) {
    printf("%s\n", aluno->nome);
}