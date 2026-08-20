#include "NVS_Utils.h"
#include "ReadButton.h"
#include "FlowRead.h"
#include "LittleFS_Utils.h"
#include "FS.h"
#include "Globals.h"
#include <nvs_flash.h>
#include <nvs.h>
#include <LittleFS.h>
#include "bitm.h"
#include "Libraries/bitmapsLarge/bitmapsLarge.h"
#include "Libraries/Funcoes/funcoes.h"
#include "Libraries/TelaPrincipal/TelaPrincipal.h"
#include "Libraries/TelaConfiguracao/TelaConfiguracao.h"
#include <Adafruit_GFX.h>     // Core graphics library
#include <Adafruit_ST7735.h>  // Hardware-specific library for ST7735
#include <Adafruit_ST7789.h>  // Hardware-specific library for ST7789
#include <SPI.h>
#include "esp_task.h"
#include <freertos/semphr.h>


// definições do LCD
#define TFT_CLK 27   //13 18 (SCLK)
#define TFT_MOSI 14  //11 23 (mosi)
#define TFT_DC 12    //A1 34 (dc)
#define TFT_RST 2    //4  35
#define TFT_CS 13    //8 3 (CS)
#define TFT_MISO

File root;
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST);

ConfigState config = { false, 1, false, 100, 50, 0 };

float pvolume = 0;
char txt[10];
int comando = 0;
int valor = 0;



void show_img(int hight, int width, int startX, int startY, const String &arrayName);
void exibirTela1configuracao();
void exibirTela2configuracao();
void setupButtonPins();
void waitForButtonPress();
void exibirTelaIniciar();
void text_box(String txt_1, String txt_2);
void atualizarBarra(float pvolume);
void atualizarValores();
void selectChannel(int channel);
int readButton_Mult(int channel);
void outPut(int channel, bool state);  // Função que da output
void TaskVazao(void *parameter);


void setup() {

  pinMode(14, OUTPUT);
  pinMode(27, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(SOL, OUTPUT);
  pinMode(SOL_READ, INPUT);

  Serial.begin(115200);

  setup_FlowRead_pin();
  setupButtonPins();  // Configura os pinos de botões
  volume = 0; // Volume que passou pelo sensor até o momento

  // Inicializa o NVS
  esp_err_t err = nvs_flash_init();
  if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    err = nvs_flash_init();
  }
  ESP_ERROR_CHECK(err);

  // Carrega os valores salvos do NVS
  config.vol_final = loadFromNVS("vol_final", 100);
  config.fat_cor = loadFromNVS("fat_cor", 8);

  Serial.printf("Valores carregados: vol_final = %d, fat_cor = %d\n", config.vol_final, config.fat_cor);

  // Inicializa o LittleFS
  if (!LittleFS.begin()) {
    Serial.println("Erro ao montar o LittleFS");
    return;
  }
  Serial.println("LittleFS montado com sucesso");
 
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);              // Rotação de 90 graus (ajuste conforme necessário)
  tft.fillScreen(ST7735_WHITE);    // Preencha a tela com a cor preta
  tft.setTextSize(1);              // Tamanho do texto
  tft.setTextColor(ST7735_BLACK);  // Cor do texto

 // Cria o mutex para proteger o acesso aos dados de fluxo
  
  xFlowDataMutex = xSemaphoreCreateMutex(); // <--- MOVIDO PARA DENTRO DE setup()
  if (xFlowDataMutex == NULL) {
    Serial.println("Erro ao criar o mutex para dados de fluxo!");
  }
// Cria uma tarefa dedicada à leitura do sensor de vazão no Core 0
xTaskCreatePinnedToCore(
  TaskVazao,            // Função da tarefa
  "TaskVazao",          // Nome da tarefa (para depuração)
  30000,                // Tamanho da pilha (recomenda-se pelo menos 10000)
  NULL,                 // Parâmetros da tarefa
  10,                    // Prioridade da tarefa
 NULL,                 // Handle da tarefa
  0                     // Core onde a tarefa será executada (0 para Core 0)
);

}


void loop() {

  exibirTelaPrincipal();
  delay(50);
  while (!config.configMode || !config.start) {
    waitForButtonPress();

    ButtonResult result = readButton(config.configMode, config.configTela, config.start);

    config.configMode = result.configMode;
    config.start = result.start;

    if (config.configMode) {  //Verifica a variavel que da acesso ao menu de configuração
      configmode_rotine(config);
      break;
    } else if (config.start) {  //Verifica a variavel que da inicio ao enchimento
      start_rotine(config);
      break;
    }
  }
}

void start_rotine(ConfigState &config) {
  float pvolume_anterior = -1.0;
  exibirTelaIniciar();
  atualizarBarra(pvolume);
   // Resetar o volume acumulado e contadores de pulso no INÍCIO do enchimento
  if (xSemaphoreTake(xFlowDataMutex, portMAX_DELAY) == pdTRUE) {
    //portENTER_CRITICAL(&contarPulsoMux);
    volume = 0;
    vartempo.cont_sens_flux = 0;
    vartempo.lastUpdatePulso = 0;
    vartempo.tempo_seg = 0;
    vartempo.lastUpdateTime = millis();
    //portENTER_CRITICAL(&contarPulsoMux);

    xSemaphoreGive(xFlowDataMutex);
  }
   else {
    Serial.println("Erro: Não foi possível pegar o mutex em start_rotine para resetar variáveis!");
  }

  digitalWrite(SOL, HIGH);//Abre a solenoide
  digitalWrite(LED, HIGH);  //Liga o led
  //delay(10);
  while (config.start) {
    
    
    if (xSemaphoreTake(xFlowDataMutex, 10 / portTICK_PERIOD_MS) == pdTRUE) {
      pvolume = volume; // copia segura
      xSemaphoreGive(xFlowDataMutex);
    }

    if (abs(pvolume - pvolume_anterior) > 1.0) {
      atualizarBarra(pvolume);
      atualizarValores();
      pvolume_anterior = pvolume;
    }
    bool solenoide_status = digitalRead(SOL_READ);

    ButtonResult result = readButton(config.configMode, config.configTela, config.start);

    if (result.valor == 8) {
      if (xSemaphoreTake(xFlowDataMutex, 10 / portTICK_PERIOD_MS) == pdTRUE) {
        finish(volume, vazao);
        digitalWrite(SOL, LOW);
        digitalWrite(LED, LOW);
      xSemaphoreGive(xFlowDataMutex);
      }
      break;
    }

    vTaskDelay(200 / portTICK_PERIOD_MS); // Uso preferível a delay() em FreeRTOS em tasks
  }
  digitalWrite(SOL, LOW);
  digitalWrite(LED, LOW);
  pvolume = 0;
}

void configmode_rotine(ConfigState &config) {
  exibirTela1configuracao();
  while (config.configMode) {  // Laço para configuração do menu de enchimento
    waitForButtonPress();
    ButtonResult result = readButton(config.configMode, config.configTela, config.start);  // inicia a função de botões da área de configuração
    config.read_config = result.valor;

    switch (config.read_config) {
      case 1:
        // Botão 1: Acrescenta 1 à variável vol_final
        if (config.configTela == 1) {
          config.vol_final++;

          text_box(String(config.vol_final), "L");
          delay(50);
        } else if (config.configTela == 2) {
          config.fat_cor++;

          text_box(String(config.fat_cor), " ");
          delay(50);
        }

        break;
      case 2:
        // Botão 2: Diminui 1 à variável vol_final
        if (config.configTela == 1) {

          config.vol_final--;
          if (config.vol_final < 0) {
            config.vol_final = 0;
          }
          text_box(String(config.vol_final), "L");
          delay(50);

        } else if (config.configTela == 2) {

          config.fat_cor--;
          if (config.fat_cor < 0) {
            config.fat_cor = 0;
          }
          text_box(String(config.fat_cor), " ");
          delay(50);
        }
        break;

      case 3:
        config.configMode = 0;
        // Salva os novos valores no NVS
        saveToNVS("vol_final", config.vol_final);
        saveToNVS("fat_cor", config.fat_cor);
        Serial.printf("Valores salvos: vol_final = %d, fat_cor = %d\n", config.vol_final, config.fat_cor);
        break;
      case 5:
        config.configTela = 2;
        exibirTela2configuracao();
        break;
      case 6:
        config.configTela = 1;
        exibirTela1configuracao();
        break;
    }
  }  //fim while
}

void TaskVazao(void *parameter) {
  (void) parameter;

  for (;;) {
    bool solenoide_status = digitalRead(SOL_READ);
    FlowRead(solenoide_status, config.vol_final, config.fat_cor);
    vTaskDelay(100 / portTICK_PERIOD_MS); // A cada 100ms
  }
}

