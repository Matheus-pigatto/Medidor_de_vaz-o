#ifndef LITTLEFS_UTILS_H
#define LITTLEFS_UTILS_H

#include <LittleFS.h>
/**
 * Salva um arquivo de texto no sistema de arquivos LittleFS.
 * @param nomeArquivo Nome do arquivo a ser salvo (ex.: "/exemplo.txt").
 * @param conteudo Conteúdo a ser escrito no arquivo.
 */
void salvarArquivoTXT(const char* nomeArquivo, const char* conteudo);
/**
 * Lê e imprime o conteúdo de um arquivo de texto no sistema de arquivos LittleFS.
 * @param nomeArquivo Nome do arquivo a ser lido (ex.: "/exemplo.txt").
 */
File lerArquivoTXT(const char* nomeArquivo);
/**
 * Lista todos os arquivos no sistema de arquivos LittleFS.
 */
void listarArquivos();

/**
 * Exclui um arquivo do sistema de arquivos LittleFS.
 * @param nomeArquivo Nome do arquivo a ser excluído (ex.: "/exemplo.txt").
 */
void excluirArquivo(const char* nomeArquivo);
/**
 * Lista todos os arquivos no sistema de arquivos LittleFS.
 */
bool isLittleFSInitialized();

#endif