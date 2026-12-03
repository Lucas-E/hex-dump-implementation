#include <stdio.h>                  /* Funções de entrada/saída: FILE, fread, printf */
#include <ctype.h>                  /* Função isprint para verificar caracteres ASCII imprimíveis */
#include <stdlib.h>                 /* Utilitários gerais da biblioteca padrão C */
#include "../constants/constants.h" /* Constante BYTE_SIZE_PER_LINE (16 bytes por linha) */

/*
 * Realiza o dump hexadecimal do conteúdo de um arquivo.
 * A cada iteração, lê até BYTE_SIZE_PER_LINE bytes e imprime:
 * 1) o offset (posição inicial do bloco em hexadecimal com 8 dígitos);
 * 2) os bytes lidos em hexadecimal (com um espaço extra após o 8º byte);
 * 3) a representação textual (ASCII) dos bytes, substituindo não imprimíveis por '.'.
 */
void hex_dumper(FILE *filePtr)
{
    /* Buffer que armazena os bytes lidos em cada linha (unsigned char evita extensão de sinal). */
    unsigned char buffer[BYTE_SIZE_PER_LINE];
    /* Quantidade real de bytes retornados em cada chamada de fread. */
    size_t read_bytes;
    /* Deslocamento acumulado (posição em bytes) desde o início do arquivo. */
    size_t offset = 0;

    /*
     * Lê continuamente blocos de até sizeof(buffer) bytes (1 byte por elemento).
     * O laço continua enquanto houver pelo menos 1 byte lido (até atingir EOF ou erro).
     */
    while ((read_bytes = fread(buffer, 1, sizeof(buffer), filePtr)) > 0)
    {
        /* Exibe o offset atual em hexadecimal com 8 dígitos preenchidos com zeros à esquerda (%08zx). */
        printf("%08zx  ", offset);

        /* Percorre os bytes lidos para imprimi-los em representação hexadecimal. */
        for (size_t i = 0; i < read_bytes; i++)
        {
            if (i < read_bytes)
            {
                /* Imprime cada byte com 2 dígitos hexadecimais em minúsculas (ex: 0a, 74). */
                printf("%02x ", buffer[i]);
            }
            else
            {
                /* Espaçamento de preenchimento (padding) para alinhar linhas incompletas. */
                printf("   ");
            }

            /* Adiciona um espaço extra após o 8º byte (índice 7) para dividir a linha em dois blocos de 8 bytes. */
            if (i == 7)
            {
                printf(" ");
            }
        }

        /* Espaço separador entre a coluna hexadecimal e a coluna de texto ASCII. */
        printf(" ");

        /* Percorre os mesmos bytes para exibir sua versão legível em ASCII. */
        for (size_t i = 0; i < read_bytes; i++)
        {
            /* Verifica se o byte corresponde a um caractere imprimível da tabela ASCII. */
            if (isprint(buffer[i]))
            {
                /* Exibe o caractere original. */
                printf("%c", buffer[i]);
            }
            else
            {
                /* Substitui caracteres de controle/não imprimíveis (como '\n', '\0') por '.'. */
                printf(".");
            }
        }

        /* Finaliza a linha atual de exibição. */
        printf("\n");
        /* Avança o offset para o próximo bloco de bytes. */
        offset += BYTE_SIZE_PER_LINE;
        /* Imprime uma linha em branco adicional entre os blocos exibidos. */
        printf("\n");
    }
}
