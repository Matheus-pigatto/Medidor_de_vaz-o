#ifndef TELACONFIGURACAO_H
#define TELACONFIGURACAO_H
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "Globals.h" // Certifique-se de que o caminho está correto

extern Adafruit_ST7735 tft;




void exibirTela1configuracao();
void exibirTela2configuracao();
void text_box(String txt_1, String txt_2);

#endif