#include "TelaPrincipal.h"
#include <Adafruit_ST7735.h>
#include <Adafruit_GFX.h>
#include "Libraries/bitmapsLarge/bitmapsLarge.h"
#include "Libraries/Funcoes/funcoes.h"


void exibirTelaPrincipal(){
  show_img(50, 50, tft.width() - 50, 0, logo);
  show_txt(5,5,"CONTROLADOR",1,0,false,0,0,0,0,0);
  show_txt(6,6,"CONTROLADOR",1,0,false,0,0,0,0,0);
  show_txt(5,14,"DE ENCHIMENTO",1,0,false,0,0,0,0,0);
  show_txt(6,15,"DE ENCHIMENTO",1,0,false,0,0,0,0,0);
  show_txt(10,40,"Volume de",1,0,false,0,0,0,0,0);
  show_txt(10,48,"enchimento:",1,0,false,0,0,0,0,0);

  show_img(13, 47, 3, 110, botao_normal);
    tft.setCursor(9, 113);
    tft.println("Config");

  show_img(13, 47, 56, 110, botao_normal);
    tft.setCursor(59, 113);
    tft.println("Iniciar");

  show_img(13, 47, 110, 110, botao_normal);
    tft.setCursor(118, 113);
    tft.println("Parar");

  
  show_img(23, 45, 10, 65, caixa_texto);
  show_txt(17,70,String(vol_final),2,0,false,0,0,0,0,0);
  //Serial.println("Volume de enchimento: " + String(vol_final) + "L");  // informa o volume de enchimento configurado

}