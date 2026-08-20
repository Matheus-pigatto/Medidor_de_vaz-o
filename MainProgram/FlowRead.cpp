#include "FlowRead.h"
#include "Globals.h"
#include <Arduino.h>
#include <freertos/semphr.h> // Adicione esta linha para o mutex
#include "esp_log.h"

// defininções
#define SENSOR_VAZAO 4 // Recebe o pulso do medidor de vazão
QueueHandle_t xPulseQueue; 

//Variaveis
float volume = 0.0f;
float vazao = 0.0f;
unsigned long pulsoAtual = 0; // variavel que determina o pulso atual
tempo vartempo = {0, 0, 0, 0, 0, 0, 0}; // <--- ADICIONE ESTA LINHA AQUI!


// Variáveis globais (extern)
extern ConfigState config;
extern tempo vartempo;
SemaphoreHandle_t xFlowDataMutex;


void setup_FlowRead_pin() {
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(SOL, OUTPUT);
  pinMode(SOL_READ, INPUT);
  pinMode(SENSOR_VAZAO, INPUT_PULLUP); // determina o tipo de estado do pino do sensor de vazão = pino de entrada de dados
  attachInterrupt(digitalPinToInterrupt(SENSOR_VAZAO), contar_pulso, FALLING);
  xPulseQueue = xQueueCreate(10, sizeof(uint32_t)); // Cria uma fila para 10 pulsos
  if (xPulseQueue == NULL) {
    ESP_LOGE("Fila de pulso","Erro ao criar a fila de pulsos!");
    //Serial.println("Erro ao criar a fila de pulsos!");
  }
  // Inicializa as variáveis de tempo para começar a leitura corretamente
  vartempo.lastUpdateTime = millis();
  vartempo.lastUpdatePulso = vartempo.cont_sens_flux; // No início, cont_sens_flux é 0.

}


 
  // LOGICA DE FUNCIONAMENTO DO SISTEMA 
  //Serial.println("Dentro do Flowread");
  //Serial.println("....");
  float FlowRead(bool solenoide_status, int vol_total , int fator_correcao){
    if (xSemaphoreTake(xFlowDataMutex, portMAX_DELAY) == pdTRUE) {
      uint32_t ulReceivedPulses = 0;   // Lê todos os pulsos acumulados na fila desde a última chamada   
      while (xQueueReceive(xPulseQueue, &ulReceivedPulses, 0) == pdTRUE){
      vartempo.cont_sens_flux += ulReceivedPulses;  
      }
     // Tenta pegar o mutex
      // *** SEÇÃO CRÍTICA: Variáveis compartilhadas são modificadas aqui ***
      // Exemplo: vartempo.cont_sens_flux, vartempo.frequencia, volume, vazao
      // Isso acontece dentro de tempoConvert e instant_flow, que são chamadas por FlowRead
    config.fat_cor = fator_correcao;
    unsigned long tempoAtual = millis();  
    tempoConvert(vartempo, tempoAtual); //converte o tempo
    float progress = 0.0f; // Variável para armazenar o valor de retorno
    
    if (solenoide_status == HIGH) { 
      // Condição para calculo do volume se a solenoide estiver ligada
      float pulsos_por_litro_efetivo = PULSOS_POR_LITRO_NOMINAL + ((float)config.fat_cor - 50.0f);
      vazao = instant_flow(vartempo.frequencia);//vazão instântania
      volume += ((float)vartempo.pulsoDecorrido / pulsos_por_litro_efetivo);
      volume = vazao *(vartempo.tempo_seg/60.0f); //Volume enchido é medido em vazão = l/min por isso tempo_seg/60
 
      ESP_LOGI("Solenoide High","...Dentro do if...");
      ESP_LOGI("Vazão instantanea","O valor da vazão atual: %d", vazao);
      ESP_LOGI("Volume Atual","O valor do volume enchido: %d", volume);

      if (volume >= vol_total) { // Lógica para terminar o enchimento
        finish(volume, vazao);
        return 100.0f ;
      }
      else {
        progress = (volume / vol_total) * 100.0f;
        ESP_LOGI("Total enchido","Foram enchido no total %d %", progress);
      }
    }   
    else { 
        // Se solenoide_status == LOW (desligada)
        // Se a solenoide está desligada, a vazão é 0 e o volume não aumenta.
        // Pode ser útil resetar os pulsos se a solenoide está desligada E o cont_sens_flux > 0
        // para garantir que não haja pulsos "residuais" entre ciclos de enchimento.
        // Ou isso deve ser feito APENAS no inicio de um novo ciclo de enchimento na start_rotine.
       if (vartempo.cont_sens_flux > 0) { // Se ainda há pulsos mas a solenoide está LOW, reseta o contador
            vartempo.cont_sens_flux = 0;
            vartempo.lastUpdatePulso = 0; // Também zera o ponto de referência.
        }
        vazao = 0.0f; // Quando a solenoide está desligada, a vazão é 0.
        progress = (volume / vol_total) * 100.0f; // Retorna o progresso atual.
    }
    xSemaphoreGive(xFlowDataMutex); // Libera o mutex
    return 0.0f; 
    } 
    else {
    ESP_LOGE("Mutex","Não foi possível pegar o mutex em FlowRead!");

  }
    return 0.0f; // Fallback, embora o `if/else` deva cobrir. [cite: 75]
}

  
float instant_flow(float frequencia) {
  //Função para calcular a vazão instantânia
  //float pulsos_por_litro_ajustado = PULSOS_POR_LITRO_NOMINAL + (float)config.fat_cor;
  float pulsos_por_litro_efetivo = PULSOS_POR_LITRO_NOMINAL + ((float)config.fat_cor - 50.0f); // 
  float q = (frequencia * 60.0f) / pulsos_por_litro_efetivo;
  //delay(500);
  //Serial.print("Vazão média de: ");
  //Serial.print(q);
  //Serial.println(" l/min");
  return q;
}


void contar_pulso() {
  static unsigned long ultimoTempoPulso = 0;
  unsigned long tempoAtual = millis();
  if (tempoAtual - ultimoTempoPulso > 10) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    uint32_t ulPulses = 1; // Envia 1 para cada pulso
    xQueueSendFromISR(xPulseQueue, &ulPulses, &xHigherPriorityTaskWoken);
    if (xHigherPriorityTaskWoken) {
      portYIELD_FROM_ISR();
      }
    ultimoTempoPulso = tempoAtual;
  }
}

void taskFinish(void *parameter){
  (void) parameter;
  //Serial.println("Dentro do finish");
  //delay(200);
  digitalWrite(SOL, LOW);
  digitalWrite(LED, LOW);
  for (int i = 0; i<5; i++ ) {
    digitalWrite(BUZZER, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(BUZZER, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }

  digitalWrite(LED, LOW);
  // Após terminar o ciclo do buzzer, a tarefa se auto-deleta
  vTaskDelete(NULL);

  
}

void finish(float volume, float vazao){
  xTaskCreate(
    taskFinish,            // Função da tarefa
    "FinishTask",          // Nome da tarefa
    2048,                  // Tamanho da pilha (ajuste se necessário, 2KB geralmente é suficiente)
    NULL,                  // Parâmetros da tarefa
    1,                     // Prioridade da tarefa (baixa, pois é apenas um feedback)
    NULL                   // Handle da tarefa
  );
  config.start = false;
  // Debug
  ESP_LOGI("Finishi task","... O finishi foi acionado...");
  ESP_LOGI("Vazão instantanea","O valor da vazão atual: %d L/min", vazao);
  ESP_LOGI("Volume Atual","O valor do volume enchido: %d L", volume); 
  //Serial.print("Volume final: ");
  //Serial.print(volume);
  //Serial.print(" L | Vazão final: ");
  //Serial.print(vazao);
  //Serial.println(" L/min");


}
void tempoConvert(tempo& vartempo, unsigned long tempoAtual){
  // Função para converter o tempodecorrido em segundos toda vez que ele passar de 1000ms
  // Está função tambem atualizar o valor do tempo em segundos
  // Esta função atualiza a prequencia instântania
  //---------------------------------------------------------------------------------------
  
  vartempo.tempoDecorrido = tempoAtual - vartempo.lastUpdateTime;

    if (vartempo.tempoDecorrido >= 1000) { // converte o tempo para seg
      vartempo.pulsoDecorrido = vartempo.cont_sens_flux - vartempo.lastUpdatePulso;
      vartempo.lastUpdatePulso = vartempo.cont_sens_flux;
      vartempo.lastUpdateTime = tempoAtual;
      
      if (vartempo.tempoDecorrido > 0) {
        vartempo.frequencia = (float)vartempo.pulsoDecorrido / ((float)vartempo.tempoDecorrido / 1000.0f);
      } else {
        vartempo.frequencia = 0.0f;
      } // Convertendo os pulsos do sensor de fluxo para Hz
      //vartempo.frequencia = 9;
      vartempo.tempo_seg++;//incremento da função de segundo pois atingiu 1000ms
      vartempo.tempoDecorrido = 0;// zera tempo decorrido para que possa calcular os proximos ms
    }
}



    
