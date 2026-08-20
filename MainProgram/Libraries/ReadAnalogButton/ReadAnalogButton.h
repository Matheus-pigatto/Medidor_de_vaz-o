#ifndef READ_ANALOG_BUTTON_H
#define READ_ANALOG_BUTTON_H

#include <Arduino.h>

// Função para ler o botão e retornar informações
int readAnalogButton(int buttonValue, bool& configMode);
// Função para pausar o menu atdé que um botão seja clicado
bool buttonPressed();
// Função de menu da configuração
int readButtonConfig(int buttonValue);

#endif