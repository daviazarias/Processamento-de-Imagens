#ifndef _H_IMGLIB
#define _H_IMGLIB

#define RED(px) px >> 16 & 0xff
#define GREEN(px) px >> 8 & 0xff
#define BLUE(px) px & 0xff

#define PIXEL(r,g,b) (r << 16 | g << 8 | b)

typedef struct image {
    int nc,
        nl,
        ml,
        tp;
    int *px;
} *image;

enum {
    BW = 1,
    GRAY = 2,
    COLOR = 3
};

image abrir_imagem(char *nome);
void salvar_imagem(image img, char *nome);
void renomear(char *bf, const char *append, const char *nome_original);
image copiar_imagem(image img);
void desaloca_imagem(image img);
image aloca_imagem(int nc, int nl, int ml, int tp);

#endif