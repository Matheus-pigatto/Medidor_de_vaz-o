#include "ReadButton.h"
#include "driver/rtc_io.h"
#include "Globals.h"


void selectChannel(int channel) {
  digitalWrite(S0, bitRead(channel, 0));
  digitalWrite(S1, bitRead(channel, 1));
  digitalWrite(S2, bitRead(channel, 2));
  digitalWrite(S3, bitRead(channel, 3));
}

void setupButtonPins(){
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  
}
//Função para leitura dos botões

int readButton_Mult(int channel) {
  selectChannel(channel);               // Seleciona o canal
  pinMode(SIG, INPUT_PULLUP);           // Configura SIG como entrada
  int buttonState = digitalRead(SIG);   // Lê o estado do botão
  return buttonState;
}
//Função de OUTPUT dos botões

void outPut(int channel, bool state) {
  selectChannel(channel);               // Seleciona o canal
  pinMode(SIG, OUTPUT);                 // Configura SIG como saída
  digitalWrite(SIG, state);             // Define o estado do LED
}

ButtonResult readButton(bool& configMode, short configTela, bool& start) {
  short valor = 0;
  
      if (readButton_Mult(11)==HIGH && configMode == true){
        valor = 1; // Incrementar
      } else if (readButton_Mult(12)==HIGH && configMode == true){
        valor = 2;// Decrementar
      } else if (readButton_Mult(13)==HIGH && configMode == true){  
        valor = 3;//Confirmar 
      } else if (readButton_Mult(14)==HIGH && !configMode && configTela==1){
        configMode = true;
        valor = 4;//Entrar em configuração
      } else if (readButton_Mult(14)==HIGH && configMode){
        if (configTela == 1) {
          configTela = 2;//muda para tela 2
          valor = 5;
        } else {
          configTela = 1;
          valor = 6;
        }
      } else if (readButton_Mult(15)==HIGH && !start){
          start = true;
          valor = 7;
        }
        else if (readButton_Mult(15)==HIGH && start){
          start = false;
          valor = 8; //finaliza enchimento
        }
        else{
          valor = 0;
        }
      

  return ButtonResult{valor, configMode, configTela, start};
}    



void waitForButtonPress() {

   // Mantem o programa em um laço ate o botao ser clicado
   while (true) {
  
    if (readButton_Mult(11) == HIGH || readButton_Mult(14) == HIGH || 
      readButton_Mult(12) == HIGH || readButton_Mult(15) == HIGH || 
      readButton_Mult(13) == HIGH) {
      break;
    
    }
  delay(50);
  }
}
