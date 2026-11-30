#include <stdio.h>
#include <stdlib.h>
#include "imagem.h"

struct tImagem {
    int lin, col;
    void *valores;
    int qtdPixels;
    Tipo tipo;
    int tamBytes;
};

/**
 * @brief Função para ler uma imagem de um arquivo binário e aloca-la na memória.
 * A função também armazena o número de bytes lidos na estrutura Imagem.
 * @param path O caminho para o arquivo de imagem.
 * @return Um ponteiro para a imagem lida. Se houver erro (de leitura ou alocação de memória), a função imprime uma mensagem de erro e termina o programa.
 */
Imagem *LerImagem(const char *caminho) {
    Imagem *img = (Imagem *) calloc(1, sizeof(Imagem));
    img->valores = NULL;
    img->qtdPixels = 0;
    img->tamBytes = 0;
    FILE *arq = fopen(caminho, "rb");
    img->tamBytes += fread(&img->lin, 1, sizeof(int), arq);
    img->tamBytes += fread(&img->col, 1, sizeof(int), arq);
    img->tamBytes += fread(&img->tipo, 1, sizeof(int), arq);
    img->valores = (void *) realloc(img->valores, (img->lin * img->col)*4);
    img->tamBytes += fread(img->valores, img->lin*img->col , 4, arq);
    // for (int i = 0; i < img->lin * img->col; i++) {
    //     img->valores = (void *) realloc(img->valores, (img->qtdPixels + 1)*sizeof(int));
    //     img->tamBytes += fread(&img->valores[img->qtdPixels], sizeof(int), 1, arq);
    //     img->qtdPixels++;
    // }
    fclose(arq);
    return img;

}

/**
 * @brief Função para destruir uma imagem.
 * @param img A imagem a ser destruída.
 */
void DestruirImagem(Imagem *img) {
    // for (int i = 0; i < img->lin * img->col; i++) {
    //     free(img->valores[i]);
    // }
    free(img->valores);
    free(img);
}

/**
 * @brief Função para obter o número de bytes lidos de uma imagem.
 * @param img A imagem.
 * @return O número de bytes lidos.
 */
int ObterNumeroBytesLidos(Imagem *img) {
    return img->tamBytes;
}

/**
 * @brief Função para imprimir uma imagem.
 * @param img A imagem.
 */
void ImprimirImagem(Imagem *img) {
    int cont = 0;
    if (img->tipo == INT) {
        for (int i = 0; i < img->col; i++) {
            //img->valores = (int *) img->valores;
            for (int j = 0; j < img->lin; j++) {
                printf("%d ", ((int *) img->valores)[cont]);
                cont++;
            }
            printf("\n");
        }
    }
    else if (img->tipo == FLOAT) {
        for (int i = 0; i < img->col; i++) {
            //img->valores = (int *) img->valores;
            for (int j = 0; j < img->lin; j++) {
                printf("%.2f ", ((float *) img->valores)[cont]);
                cont++;
            }
            printf("\n");
        }
    }
    
}