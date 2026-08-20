#include "TelaPrincipal.h"
#include <Adafruit_ST7735.h>
#include <Adafruit_GFX.h>
#include "Libraries/bitmapsLarge/bitmapsLarge.h"
#include "Libraries/Funcoes/funcoes.h"
#include "Globals.h" // Certifique-se de que o caminho está correto
#include <freertos/semphr.h> // Adicione esta linha para o mutex

extern char txt[10];
extern float volume;
extern float vazao;
extern ConfigState config;
extern tempo vartempo;


void show_img( byte hight,  byte width,  byte startX,  byte startY, const String &arrayName);


void exibirTelaIniciar(){
  tft.fillScreen(ST7735_WHITE);

  show_img(50, 50, tft.width()-50, 0, "LOGO");

  show_txt(10, 10, "Volume final:", 1,0, false, 0, 0, 0, 0, 1);

  snprintf(txt, sizeof(txt), "%luL", config.vol_final);

  show_txt(20, 20, String(txt), 2, 3, false, 0, 0, 0, 0, 1);

  show_txt(10, 38, "Volume atual:", 1,0, false, 0, 0, 0, 0, 1);

  show_txt(10, 53, String(volume), 1,0, false, 0, 0, 0, 0, 1);

  show_txt(10, 68, "Vazao:", 1,0, false, 0, 0, 0, 0, 1);

  show_txt(10, 88, String(vazao), 1,0, false, 0, 0, 0, 0, 1);

  show_img(13, 47, 3, 110, "BOTAO01");
  show_txt(9, 113, "Config", 1, 0, false, 0, 0, 0, 0, 0);

  show_img(13, 47, 56, 110, "BOTAO02");
  show_txt(59, 113, "Iniciar", 1, 0, false, 0, 0, 0, 0, 0);

  show_img(13, 47, 110, 110, "BOTAO01");
  show_txt(118, 113, "Parar", 1, 0, false, 0, 0, 0, 0, 0);
}

void atualizarBarra(float pvolume) {
    int faixa = (int)(pvolume / 10); // Converte o percentual para faixas de 0 a 10



    switch (faixa) {
        case 0: // 0% - 9% 
            show_img(45, 13, tft.width()-35, 55, "N_0");
            break;
        case 1: // 10% - 19%
            show_img(45, 13, tft.width()-35, 55, "N_10");
            break;
        case 2: // 20% - 29%
            show_img(45, 13, tft.width()-35, 55, "N_20");
            break;
        case 3: // 30% - 39%
            show_img(45, 13, tft.width()-35, 55, "N_30");
            break;
        case 4: // 40% - 49%
            show_img(45, 13, tft.width()-35, 55, "N_40");
            break;
        case 5: // 50% - 59%
            show_img(45, 13, tft.width()-35, 55, "N_50");
            break;
        case 6: // 60% - 69%
            show_img(45, 13, tft.width()-35, 55, "N_60");
            break;
        case 7: // 70% - 79%
            show_img(45, 13, tft.width()-35, 55, "N_70");
            break;
        case 8: // 80% - 89%
            show_img(45, 13, tft.width()-35, 55, "N_80");
            break;
        case 9: // 90% - 99%
            show_img(45, 13, tft.width()-35, 55, "N_90");
            break;
        case 10: // 100% ou mais
            show_img(45, 13, tft.width()-35, 55, "N_100");
            break;
        default:
            // Caso algo fora do esperado aconteça
            show_img(45, 13, tft.width()-35, 55, "N_0");
            break;
    }
}

void atualizarValores() {
    if (xSemaphoreTake(xFlowDataMutex, portMAX_DELAY) == pdTRUE) {
    // *** SEÇÃO CRÍTICA: Variáveis compartilhadas são lidas aqui ***
    // Estas são as variáveis que TaskVazao (Core 0) está atualizando
    // e que você quer exibir no Core 1.

    // Exemplo de impressão no Serial Monitor:
    Serial.print("Vazao: ");
    Serial.print(vazao, 2); // Exibe com 2 casas decimais
    Serial.print(" L/min | Volume: ");
    Serial.print(volume, 2); // Exibe com 2 casas decimais
    Serial.println(" L");

    Serial.print("Frequencia: ");
    Serial.print(vartempo.frequencia, 2);
    Serial.print(" Hz | Pulsos Totais: ");
    Serial.println(vartempo.cont_sens_flux);
    // Limpa e atualiza o volume final
    tft.fillRect(20, 20, 50, 10, ST7735_WHITE); // Limpa a área
    snprintf(txt, sizeof(txt), "%dL", config.vol_final);
    show_txt(20, 20, String(txt), 2, 3, false, 0, 0, 0, 0, 1);

    // Limpa e atualiza o volume atual
    tft.fillRect(10, 53, 100, 10, ST7735_WHITE);
    show_txt(10, 53, String(volume, 2), 1, 0, false, 0, 0, 0, 0, 1);

    // Limpa e atualiza a vazão
    tft.fillRect(10, 88, 100, 10, ST7735_WHITE);
    show_txt(10, 88, String(vazao, 2), 1, 0, false, 0, 0, 0, 0, 1);

    xSemaphoreGive(xFlowDataMutex); // Libera o mutex
  } else {
    Serial.println("Erro: Não foi possível pegar o mutex em atualizarValores!");
  }
}