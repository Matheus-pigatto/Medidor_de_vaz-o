#ifndef NVS_UTILS_H
#define NVS_UTILS_H

#include <nvs_flash.h>
#include <nvs.h>

// Declarações das funções
void saveToNVS(const char* key, int value);
int loadFromNVS(const char* key, int defaultValue);

#endif