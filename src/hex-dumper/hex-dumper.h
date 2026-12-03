/* Necessário para reconhecer o tipo FILE usado na assinatura da função. */
#include <stdio.h>

/*
 * Lê um arquivo aberto em blocos e exibe no terminal o deslocamento (offset),
 * os bytes em formato hexadecimal e a representação ASCII correspondente.
 *
 * Parâmetros:
 *   filePtr - Ponteiro para o arquivo já aberto em modo de leitura binária ("rb").
 */
void hex_dumper(FILE *filePtr);
