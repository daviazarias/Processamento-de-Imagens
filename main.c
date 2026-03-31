#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "imglib.h"
#include "convolucao.h"

void imprime_vetor(int *v, int tam){
    printf("[");
    for(int i = 0; i < tam-1; i++)
        printf("%d, ", v[i]);
    if(tam > 0)
        printf("%d", v[tam-1]);
    printf("]\n");
}

image transformacao_potencia(image img, double potencia){
    int L = img->ml;
    int T[L+1];
    double c = L / pow(L,potencia);
    for(int i = 0; i <= L; i++)
        T[i] = c * pow(i, potencia);
    for(int i = 0; i < img->nl * img->nc; i++)
        img->px[i] = T[img->px[i]];
    return img;
}

image negativo(image img){
    int L = img->ml;
    int T[L+1];
    for(int i = 0; i <= L; i++)
        T[i] = L - i;
    for(int i = 0; i < img->nl * img->nc; i++)
        img->px[i] = T[img->px[i]];
    return img;
}

void equalizacao(image img){
    int L = img->ml;
    int M = img->nl;
    int N = img->nc;

    // Cálculo do histograma
    int H[L+1];
    for(int i = 0; i <= L; i++)
        H[i] = 0;
    for(int i = 0; i < img->nc * img->nl; i++)
        H[img->px[i]]++;

    // Cálculo da transformação T
    int T[L+1];
    int soma = 0;
    for(int i = 0; i <= L; i++){
        soma += H[i];
        T[i] = soma * L/(M*N);
    }

    // Equalização da imagem
    for(int i = 0; i < M*N; i++)
        img->px[i] = T[img->px[i]];
}

int main(int argc, char **argv){
    if(argc < 2){
        fprintf(stderr, "USO: ./%s <nome_arquivo>\n", argv[0]);
        exit(1);
    }
    image img = abrir_imagem(argv[1]);
    char bf[200];
    renomear(bf, "copia", argv[1]);
    salvar_imagem(img, bf);
    return 0;
}