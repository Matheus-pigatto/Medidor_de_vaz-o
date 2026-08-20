#include "ReadAnalogButton.h"


//Função para leitura dos botões

int readAnalogButton(int buttonValue, bool& configMode) {
  int valor = 0;
      if (buttonValue >= 850 && buttonValue <= 890) {
      // Será utilizado para adicionar 1 unidade à configuração;
      valor = 1;
    } else if (buttonValue >= 760 && buttonValue <= 820) {
      // Será utilizado para reduzir 1 unidade à configuração;
      valor = 2;
    } else if (buttonValue >= 720 && buttonValue <= 759) {
      // Será utilizado para acessar as configurações
      valor = 3;
    } else if (buttonValue >= 665 && buttonValue <= 710) {
      // Será utilizado para confirmar os comandos;
      Serial.println("Entrando em configuração");
      valor = 4;
      configMode = true;
      //Serial.println(configMode);
    } else if (buttonValue >= 625 && buttonValue <= 660) {
      // Será utilizado para adicionar Iniciar o enchimento;
      valor = 5;
    } else if (buttonValue >= 550 && buttonValue <= 620) {
      // Será utilizado para parar o enchimento;
      valor = 6;
    }
    ;
    //Serial.println(valor);
  delay(250);
  
  return valor;
    
}

//Função para  fazer o sistema esperar até que um botão seja clicado
bool buttonPressed() {
  #define BUTTON_PIN   A4
  int buttonValue = analogRead(BUTTON_PIN);
  delay(250);

  // Defina o limiar de acordo com o seu cenário
  // O limiar é o minimo de leitura no caso o arduino fica variando entre 1 e 6 na saida analógica.
  int limiar = 10;

  return buttonValue > limiar;
}

int readButtonConfig(int buttonValue){
  int read_config = 0;  
  // Se estiver no modo de configuração
  if (buttonValue >= 850 && buttonValue <= 890) {
    // Será utilizado para adicionar 1 unidade à configuração;
    read_config = 1;
  } else if (buttonValue >= 760 && buttonValue <= 820) {
    // Será utilizado para reduzir 1 unidade à configuração;
    read_config  = 2;
  } else if (buttonValue >= 720 && buttonValue <= 759) {
    // Será utilizado para acessar as configurações
    read_config  = 3;
    Serial.println("Saindo da configuração");
  }
  return read_config;
}
