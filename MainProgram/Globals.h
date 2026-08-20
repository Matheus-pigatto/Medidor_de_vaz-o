#ifndef GLOBALS_H
#define GLOBALS_H
#include <Arduino.h>
#include <freertos/semphr.h> // Inclua a biblioteca FreeRTOS para semáforos
#include <freertos/queue.h> 

extern QueueHandle_t xPulseQueue;

// DEFINIÇÃO DE PINOS GLOBAIS
//Pinos de saída
const int  LED = 18;
const int BUZZER = 19;
const int SOL = 5;
//pinos de entrada
const int SOL_READ = 21;
const int S0 = 32;
const int S1 = 33;
const int S2 = 25;
const int S3 = 26;
const int SIG = 22;


// Declarações externas para variáveis globais
extern float volume;
extern float vazao;
extern SemaphoreHandle_t xFlowDataMutex;
//extern portMUX_TYPE contarPulsoMux;



//Declaração do structur
struct ConfigState {
    bool configMode;
    unsigned short configTela;
    bool start;
    unsigned short vol_final;
    unsigned short fat_cor;
    unsigned short read_config;
};
extern ConfigState config;


struct tempo { 
    unsigned long tempoDecorrido;
    unsigned long pulsoDecorrido;
    unsigned int tempo_seg;
    unsigned int lastUpdateTime;
    volatile int cont_sens_flux;  // já está correto
    float frequencia;
    unsigned long lastUpdatePulso;
};
extern tempo vartempo;





#endif