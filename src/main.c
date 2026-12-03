#include <stdio.h>                   /* Funções de entrada/saída: printf, fopen, fclose, FILE */
#include <string.h>                  /* Função strlen para validar o comprimento do caminho */
#include "./hex-dumper/hex-dumper.h" /* Declaração da função hex_dumper */
#include "./get-file/get-file.h"

/*
 * Ponto de entrada da aplicação.
 * Recebe o caminho de um arquivo via linha de comando, valida os argumentos,
 * abre o arquivo em modo binário e delega a impressão do hexdump para hex_dumper().
 */
int main(int argc, char *argv[])
{
    FILE *arq = get_file(argc, argv);

    /* Executa a leitura e exibição do conteúdo do arquivo em formato hexadecimal e ASCII. */
    hex_dumper(arq);

    if (arq != stdin)
    {
        /* Fecha o descritor de arquivo para liberar os recursos do sistema operacional. */
        fclose(arq);
    }

    /* Retorna 0 indicando execução bem-sucedida. */
    return 0;
}
