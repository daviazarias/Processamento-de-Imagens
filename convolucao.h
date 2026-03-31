#ifndef _H_CONVOLUCAO
#define _H_CONVOLUCAO

#include "imglib.h"

extern const double passa_baixo[3][3];
extern const double identidade[3][3];
extern const double passa_alta[3][3];
extern const double sharpen[3][3];
extern const double prewitt_h[3][3];
extern const double prewitt_v[3][3];
extern const double sobel_h[3][3];
extern const double sobel_v[3][3];

image convolucao(image img_entrada, const double w[3][3]);

#endif