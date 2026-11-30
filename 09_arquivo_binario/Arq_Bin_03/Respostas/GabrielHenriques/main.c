#include <stdio.h>
#include "imagem.h"

int main() {
    char caminho[101];
    scanf("%s\n", caminho);
    Imagem *img = LerImagem(caminho);
    printf("Numero de bytes lidos: %d\n", ObterNumeroBytesLidos(img));
    ImprimirImagem(img);
    DestruirImagem(img);
    return 0;
}