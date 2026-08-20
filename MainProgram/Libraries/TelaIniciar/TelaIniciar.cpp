#include "TelaPrincipal.h"
#include <Adafruit_ST7735.h>
#include <Adafruit_GFX.h>
#include "Libraries/bitmapsLarge/bitmapsLarge.h"
#include "Libraries/Funcoes/funcoes.h"

void show_img(int hight, int width, int startX, int startY, const String &arrayName);


void exibirTelaIniciar(){
show_img(50, 50, tft.width()-56, 0, "logo");

show_txt(10, 10, "Volume final:", 1,0, false, 0, 0, 0, 0, 1);

snprintf(buffer, sizeof(buffer), "%luL", v_final);

show_txt(20, 20, String(buffer), 2, 3, false, 0, 0, 0, 0, 1);

show_txt(10, 38, "Volume atual:", 1,0, false, 0, 0, 0, 0, 1);

show_txt(10, 68, "Vazao:", 1,0, false, 0, 0, 0, 0, 1);


show_img(13, 47, 3, 110, "botao_normal");
  tft.setCursor(9, 113);
  tft.println("Config");

show_img(13, 47, 56, 110, "botao_acionado");
  tft.setCursor(59, 113);
  tft.println("Iniciar");

show_img(13, 47, 110, 110, "botao_normal");
  tft.setCursor(118, 113);
  tft.println("Parar");
}