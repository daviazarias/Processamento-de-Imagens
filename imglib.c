#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "imglib.h"

#define DIR_IMAGENS "imagens_saida/"

static void erro(char *msg) { 
    fprintf(stderr, "ERRO: %s.\n", msg); 
    exit(1); 
}

static void abrir_cinza(image img, FILE *arq){
    for(int i = 0; i < img->nl * img->nc; i++)
        fscanf(arq, "%d", &(img->px[i]));
}

static void abrir_colorida(image img, FILE *arq){
    for(int i = 0; i < img->nl * img->nc; i++){
        int r, g, b;
        fscanf(arq, "%d %d %d", &r, &g, &b);
        img->px[i] = PIXEL(r,g,b);
    }
}

static void salvar_cinza(image img, FILE *arq){
    for(int i = 0; i < img->nl; i++){
        for(int j = 0; j < img->nc; j++)
            fprintf(arq, "%d ", img->px[i*img->nc + j]);
        fputs("\n", arq);
    }
}

static void salvar_colorida(image img, FILE *arq){
    for(int i = 0; i < img->nl; i++){
        for(int j = 0; j < img->nc; j++){
            int pixel = img->px[i*img->nc + j];
            int r = RED(pixel);
            int g = GREEN(pixel);
            int b = BLUE(pixel);
            fprintf(arq, "%d %d %d ", r, g, b);
        }
        fputs("\n", arq);
    }
}

void renomear(char *bf, const char *append, const char *nome_original){

    char extensoes[3][5] = {".pbm", ".pgm", ".ppm"};
    char copia_nome_original[200];

    strcpy(copia_nome_original, nome_original);

    for(int i = 0; i < 3; i++){
        char *p = strstr(copia_nome_original, extensoes[i]);
        if(!p) continue;

        *p = 0;
        sprintf(bf, DIR_IMAGENS "%s_%s%s", copia_nome_original, append, extensoes[i]);
        break;
    }
}

image aloca_imagem(int nc, int nl, int ml, int tp){
    image img = (image) malloc(sizeof(struct image));
    img->nc = nc;
    img->nl = nl;
    img->ml = ml;
    img->tp = tp;
    img->px = (int*) malloc(nc * nl * sizeof(int));
    return img;
}

void desaloca_imagem(image img){
    free(img->px);
    free(img);
}

image abrir_imagem(char *nome){

    FILE *arq = fopen(nome, "r");
    char buffer[200];
    int nc, nl, ml, tipo;

    if(!arq){
        sprintf(buffer, "%s não encontrado", nome);
        erro(buffer);
    }

    fscanf(arq, "%s", buffer);
    tipo = buffer[1] - '0';
    if(buffer[0] != 'P' || tipo < BW || tipo > COLOR)
        erro("Imagem não é de nenhum formato conhecido");

    fscanf(arq, "%d %d", &nc, &nl);

    if(tipo != BW) fscanf(arq, "%d", &ml);
    else ml = 1;

    image img = aloca_imagem(nc, nl, ml, tipo);
    
    if(tipo == COLOR) abrir_colorida(img, arq);
    else abrir_cinza(img,arq);

    fclose(arq);
    return img;
}

void salvar_imagem(image img, char *nome){

    FILE *arq = fopen(nome, "w");

    int tipo = img->tp;
    fprintf(arq, "P%d\n%d %d\n", tipo, img->nc, img->nl);

    if(tipo != BW)
        fprintf(arq, "%d\n", img->ml);

    if(tipo == COLOR) salvar_colorida(img, arq);
    else salvar_cinza(img,arq);

    fclose(arq);
}

image copiar_imagem(image img){
    image copia_img = aloca_imagem(img->nc, img->nl, img->ml, img->tp);
    memcpy(copia_img->px, img->px, img->nl * img->nc * sizeof(int));
    return copia_img;
}