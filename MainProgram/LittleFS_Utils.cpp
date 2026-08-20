#include <Arduino.h>
#include "LittleFS_Utils.h"

void salvarArquivoTXT(const char* nomeArquivo, const char* conteudo) { //ex. salvarArquivoTXT("/exemplo.txt", "Olá, este é um arquivo de texto!");
  if (!isLittleFSInitialized()) return;

  File arquivo = LittleFS.open(nomeArquivo, FILE_WRITE);
  if (!arquivo) {
    Serial.println("Erro ao abrir o arquivo para escrita");
    return;
  }

  // Escreve o conteúdo no arquivo
  if (arquivo.print(conteudo)) {
    Serial.printf("Conteúdo salvo no arquivo: %s\n", nomeArquivo);
  } else {
    Serial.println("Erro ao escrever no arquivo");
  }

  // Fecha o arquivo
  arquivo.close();
}

File lerArquivoTXT(const char* nomeArquivo) { //ex. lerArquivoTXT("/exemplo.txt");
//  if (!isLittleFSInitialized()) return;

  File arquivo = LittleFS.open(nomeArquivo, FILE_READ);
  if (!arquivo) {
    Serial.printf("Erro ao abrir o arquivo: %s\n", nomeArquivo);
  }
  return arquivo;
  

  // Lê o conteúdo do arquivo
  //Serial.printf("Conteúdo do arquivo %s:\n", nomeArquivo);
  //while (arquivo.available()) {
  //  Serial.write(arquivo.read());
  //}

  // Fecha o arquivo
  arquivo.close();
}

void listarArquivos() {
  if (!isLittleFSInitialized()) return;
  Serial.println("Listando arquivos no LittleFS:");
  File root = LittleFS.open("/");
  if (!root || !root.isDirectory()) {
    Serial.println("Erro ao abrir diretório raiz");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    Serial.print("Nome do arquivo: ");
    Serial.println(file.name());
    if (file.isDirectory()) {
      Serial.println(" (diretório)");
    } else {
      Serial.printf("Tamanho: %d bytes\n", file.size());
    }
    file = root.openNextFile();
  }
}

void excluirArquivo(const char* nomeArquivo) { //ex.excluirArquivo("/exemplo.txt");
  if (!isLittleFSInitialized()) return;
  if (LittleFS.remove(nomeArquivo)) {
    Serial.printf("Arquivo excluído: %s\n", nomeArquivo);
  } else {
    Serial.printf("Erro ao excluir o arquivo: %s\n", nomeArquivo);
  }
}

bool isLittleFSInitialized() {
  static bool initialized = false;
  if (!initialized) {
    if (!LittleFS.begin()) {
      Serial.println("Erro ao inicializar o LittleFS");
      return false;
    }
    initialized = true;
  }
  return true;
}