#ifndef TELAPRINCIPAL_H
#define TELAPRINCIPAL_H
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "Globals.h" // Certifique-se de que o caminho está correto

extern Adafruit_ST7735 tft;
extern ConfigState config;

void exibirTelaPrincipal();
void text_box(String txt_1, String txt_2);


#endif