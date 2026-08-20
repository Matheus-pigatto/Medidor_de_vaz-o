#include "NVS_Utils.h"
#include <Arduino.h>

// Função para salvar valores no NVS
void saveToNVS(const char* key, int value) {
  nvs_handle_t myHandle;
  esp_err_t err = nvs_open("storage", NVS_READWRITE, &myHandle);
  if (err != ESP_OK) {
    Serial.println("Erro ao abrir NVS");
    return;
  }

  err = nvs_set_i32(myHandle, key, value);
  if (err != ESP_OK) {
    Serial.println("Erro ao salvar no NVS");
  } else {
    Serial.printf("Valor salvo: %s = %d\n", key, value);
  }

  nvs_commit(myHandle);
  nvs_close(myHandle);
}

// Função para carregar valores do NVS
int loadFromNVS(const char* key, int defaultValue) {
  nvs_handle_t myHandle;
  esp_err_t err = nvs_open("storage", NVS_READONLY, &myHandle);
  if (err != ESP_OK) {
    Serial.println("Erro ao abrir NVS");
    return defaultValue;
  }

  int32_t value = defaultValue;
  err = nvs_get_i32(myHandle, key, &value);
  if (err == ESP_ERR_NVS_NOT_FOUND) {
    Serial.printf("Chave '%s' não encontrada, usando valor padrão: %d\n", key, defaultValue);
  } else if (err != ESP_OK) {
    Serial.println("Erro ao ler do NVS");
    value = defaultValue;
  } else {
    Serial.printf("Valor carregado: %s = %d\n", key, value);
  }

  nvs_close(myHandle);
  return value;
}