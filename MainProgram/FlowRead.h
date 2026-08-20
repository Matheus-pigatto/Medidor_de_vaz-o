#ifndef FLOW_READ_H
#define FLOW_READ_H
#include "Globals.h"    

// Variáveis globais (extern)
//extern Adafruit_ST7735 tft;
//extern short buttonValue;
extern tempo vartempo;
extern float volume;
extern float vazao;
extern ConfigState config;

// Defina o valor nominal de PULSOS_POR_LITRO aqui
const float PULSOS_POR_LITRO_NOMINAL = 450.0; // Valor nominal do seu sensor YF-B5-S

// Estrutura de controle de tempo e vazão
//struct tempo {
//    unsigned long tempoDecorrido;
//    unsigned long pulsoDecorrido;
//    unsigned int tempo_seg;
//    unsigned int lastUpdateTime;
//    volatile unsigned long cont_sens_flux;
//    float frequencia;
//    unsigned long lastUpdatePulso;
//};


void setup_FlowRead_pin();
float FlowRead(bool solenoide_status, int vol_total , int fator_correcao);
float instant_flow(float frequencia);
void contar_pulso();
void tempoConvert(tempo& vartempo, unsigned long tempoAtual);
void finish(float volume, float vazao);
void taskFinish(void *parameter);

#endif

    
