#ifndef FUNCOES_H
#define FUNCOES_H

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// Função para exibiçao de texto

void show_txt(int x_ini, int y_ini, const String &txt, int txt_size, int cor_param , bool rect, int rect_Xini, int rect_Yini, int rect_Xend, int rect_Yend, int color);

// Função para exibição de imagem
void show_img(int hight, int width, int startX, int startY, const uint16_t* name_img);

#endif