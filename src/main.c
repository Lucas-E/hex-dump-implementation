#include <stdio.h>                   /* Tipos e funções de entrada/saída: FILE, stdin, fclose */
#include "./hex-dumper/hex-dumper.h" /* Declaração da função hex_dumper */
#include "./get-file/get-file.h"     /* Declaração da função get_file */

/*
 * Ponto de entrada da aplicação.
 * Obtém o fluxo de entrada (via pipe/redirecionamento em stdin ou arquivo informado
 * na linha de comando), delega a impressão do hexdump para hex_dumper() e libera
 * o recurso de arquivo ao final da execução.
 */
int main(int argc, char *argv[])
{
    /* Obtém o ponteiro para o fluxo de leitura (stdin ou arquivo aberto em modo binário). */
    FILE *arq = get_file(argc, argv);

    /* Condição necessária para executar o hexdump. O arquivo deve ter sido lido seja do stdin ou como parametro. */
    if(!arq){
        printf("Erro ao recuperar entrada");
        return -1;
    }

    /* Executa a leitura e exibição do conteúdo do arquivo em formato hexadecimal e ASCII. */
    hex_dumper(arq);

    /* Fecha apenas se for um arquivo aberto por fopen, evitando fechar o fluxo padrão stdin. */
    if (arq != stdin)
    {
        /* Fecha o descritor de arquivo para liberar os recursos do sistema operacional. */
        fclose(arq);
    }

    /* Retorna 0 indicando execução bem-sucedida. */
    return 0;
}
