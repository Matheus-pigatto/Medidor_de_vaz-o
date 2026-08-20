#ifndef TELAINICIAR_H
#define TELAINICIAR_H
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "Globals.h" // Certifique-se de que o caminho está correto

extern Adafruit_ST7735 tft;
extern ConfigState config;
extern char txt[10];
extern float vazao;
extern float volume;

void exibirTelaIniciar();
void text_box(String txt_1, String txt_2);
void atualizarBarra(float pvolume);
void atualizarValores();

#endif