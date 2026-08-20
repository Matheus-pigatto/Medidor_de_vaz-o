#include "Arduino.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "LittleFS_Utils.h"
#include "Libraries/bitmapsLarge/bitmapsLarge.h"
#include "funcoes.h"
//#include <SD.h>
//Arquivos com as funçoes repetidas
//File draw_file;

//FUNÇÃO PARA EXIBIÇÃO  DE TEXTO
/**
 * Esta é uma função de exemplo.
 *
 * Descrição mais detalhada da função, se necessário.
 *
 * @param x_ini A coordenada x inicial do texto.
 * @param y_ini A coordenada y inicial do texto.
 * @param txt O texto a ser exibido.
 * @param txt_size O tamanho da fonte do texto.
 * @param cor A cor do texto dentro da tabela cores que sera representada pelo indice posição da cor ex
 *            0 para preto, 1 para branco ...
 * @param rect Se verdadeiro, desenha um retângulo.
 * @param rect_Xini A coordenada x inicial do retângulo.
 * @param rect_Yini A coordenada y inicial do retângulo.
 * @param rect_Xend A coordenada x final do retângulo, como padrão tft.width()-10.
 * @param rect_Yend A coordenada y final do retângulo.
 * @param color A cor de preenchimento retângulo, como padrão WHITE para poder fazer telas de atualizações.
 */
void show_txt(int x_ini, int y_ini, const String &txt, int txt_size = 1, int cor_param = 0, bool rect = false, int rect_Xini = 0, int rect_Yini = 0, int rect_Xend = (tft.width()-10), int rect_Yend = 0, int color=1){
  uint16_t cores[] = {ST7735_BLACK, ST7735_WHITE, ST7735_RED, ST7735_GREEN, ST7735_BLUE, ST7735_CYAN, ST7735_MAGENTA, ST7735_YELLOW, ST7735_ORANGE};
  if (rect) {
    tft.fillRect(rect_Xini, rect_Yini, rect_Xend, rect_Yend, cores[color]);
    }
  tft.setTextSize(txt_size); 
    tft.setTextColor(cores[cor_param]);
  tft.setCursor(x_ini, y_ini);
  tft.println(txt);
}

//FUNÇÃO PARA EXIBIÇÃO DA IMAGEM
/**
  @param hight fornecer a altura da imagem.
  @param width fornecer a largura da imagem.
  @param startX informar a posição inicial no eixo X (largura) da tela.
  @param startY informar a posição inicial no eixo Y (altura) da tela.
  @param name_img informar o nome da imagem que esta no arquivo de cabeçalho bitmapsLarg.h.
  */

void show_img( byte hight,  byte width,  byte startX,  byte startY, const String &arrayName) {
    byte row, col, buffidx = 0;
    String FileName = "/" + arrayName +".txt";

    // Converte a String para const char*
    const char* fileNameCStr = FileName.c_str();

    File draw_file = lerArquivoTXT(fileNameCStr);
    if (draw_file) {
        for ( byte row = 0; row < hight; row++) {
            for ( byte col = 0; col < width; col++) {
                // Ler um valor hexadecimal de 16 bits do arquivo
                String hexValue = draw_file.readStringUntil(',');
                hexValue.trim();
                uint16_t pixelValue = strtol(hexValue.c_str(), NULL, 16);
                tft.drawPixel(startX + col, startY + row, pixelValue);
            }
        }
        draw_file.close();
    }
}
