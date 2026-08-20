#include "TelaPrincipal.h"
#include <Adafruit_ST7735.h>
#include <Adafruit_GFX.h>
#include "Libraries/bitmapsLarge/bitmapsLarge.h"
#include "Libraries/Funcoes/funcoes.h"
#include "Globals.h" // Certifique-se de que o caminho está correto

void show_img( byte hight,  byte width,  byte startX,  byte startY, const String &arrayName);

void exibirTelaPrincipal(){
  tft.fillScreen(ST7735_WHITE);

  show_img(50, 50, tft.width() - 50, 0, "LOGO");

  show_txt(5,5,"CONTROLADOR",1,0,true,5,5,80,8,1);
  show_txt(6,6,"CONTROLADOR",1,0,false,0,0,0,0,0);
  show_txt(5,14,"DE ENCHIMENTO",1,0,false,0,0,0,0,0);
  show_txt(6,15,"DE ENCHIMENTO",1,0,false,0,0,0,0,0);
  show_txt(10,40,"Volume de",1,0,false,0,0,0,0,0);
  show_txt(10,48,"enchimento:",1,0,false,0,0,0,0,0);

  show_img(13, 47, 3, 110, "BOTAO01");
    show_txt(9,113,"Config",1,0,false,0,0,0,0,0);

  show_img(13, 47, 56, 110, "BOTAO01");
    show_txt(59,113,"Iniciar",1,0,false,0,0,0,0,0);

  show_img(13, 47, 110, 110, "BOTAO01");
    show_txt(118,113,"Parar",1,0,false,0,0,0,0,0);

  text_box(String(config.vol_final)," L ");

  

}

