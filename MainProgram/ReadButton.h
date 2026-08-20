#ifndef READ_BUTTON_H
#define READ_BUTTON_H
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "Globals.h"

struct ButtonResult {
    short valor;
    bool configMode;
    short configTela;
    bool start;
};

extern Adafruit_ST7735 tft;
extern short buttonValue;
void selectChannel(int channel);
void setupButtonPins();
int readButton_Mult(int channel);
void outPut(int channel, bool state); // Função que da output

// Função para ler o botão e retornar informações
ButtonResult readButton(bool& configMode, short configTela, bool& start); 
// Função para pausar o menu atdé que um botão seja clicado
void waitForButtonPress();
bool read_sol();
int readButtonStart();
#endif