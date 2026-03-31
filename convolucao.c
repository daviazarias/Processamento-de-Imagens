#include "convolucao.h"

#define abs(x) ((x >= 0) ? x : (-x))

const double passa_baixo[3][3] = {  1/9.0, 1/9.0, 1/9.0,
                                    1/9.0, 1/9.0, 1/9.0,
                                    1/9.0, 1/9.0, 1/9.0  };

const double identidade[3][3]  = {  0.0, 0.0, 0.0,
                                    0.0, 1.0, 0.0,
                                    0.0, 0.0, 0.0  };

const double passa_alta[3][3]  = {  0.0, 1.0, 0.0,
                                    1.0, -4.0, 1.0,
                                    0.0, 1.0, 0.0  };

const double sharpen[3][3]     = {  0.0, -1.0, 0.0,
                                    -1.0, 5.0, -1.0,
                                    0.0, -1.0, 0.0  };

const double prewitt_h[3][3]   = {  -1.0, -1.0, -1.0,
                                    0.0, 0.0, 0.0,
                                    1.0, 1.0, 1.0  };

const double prewitt_v[3][3]   = {  -1.0, 0.0, 1.0,
                                    -1.0, 0.0, 1.0,
                                    -1.0, 0.0, 1.0  };

const double sobel_h[3][3]     = {  -1.0, -2.0, -1.0,
                                    0.0, 0.0, 0.0,
                                    1.0, 2.0, 1.0  };

const double sobel_v[3][3]     = {  -1.0, 0.0, 1.0,
                                    -2.0, 0.0, 2.0,
                                    -1.0, 0.0, 1.0  };

image convolucao(image img_entrada, const double w[3][3]){

    image img_saida = aloca_imagem(img_entrada->nc - 2, 
        img_entrada->nl - 2, img_entrada->ml, img_entrada->tp);

    for(int i = 0; i < img_saida->nl; i++){
        for(int j = 0; j < img_saida->nc; j++){
            double soma = 0.0;
            for(int k = -1; k <= 1; k++)
                for(int l = -1; l <= 1; l++)
                    soma += w[k+1][l+1] * img_entrada->px[(i+k+1) * img_entrada->nc + (j+l+1)];
            img_saida->px[i * img_saida->nc + j] = abs((int) soma);
        }
    }
    return img_saida;
}