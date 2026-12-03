#include <stdio.h>                   /* Funções de entrada/saída: printf, fopen, fclose, FILE */
#include <string.h>                  /* Função strlen para validar o comprimento do caminho */
#include "./hex-dumper/hex-dumper.h" /* Declaração da função hex_dumper */
#include <unistd.h>

/*
 * Ponto de entrada da aplicação.
 * Recebe o caminho de um arquivo via linha de comando, valida os argumentos,
 * abre o arquivo em modo binário e delega a impressão do hexdump para hex_dumper().
 */
int main(int argc, char *argv[])
{
    FILE *arq = NULL;
    if (!isatty(STDIN_FILENO))
    {
        arq = stdin;
    }
    else
    {
        /* Valida se exatamente 1 argumento (o caminho do arquivo) foi passado além do nome do programa. */
        if (argc != 2)
        {
            printf("O path do arquivo deve ser especificado\n");
            return -1;
        }

        /* Obtém o caminho do arquivo informado pelo usuário na linha de comando. */
        char *file_path = argv[1];

        /* Verifica se o argumento informado não é uma string vazia. */
        if (strlen(file_path) == 0)
        {
            printf("O path do arquivo deve ser especificado");
            return -1;
        }

        /* Abre o arquivo em modo leitura binária ("rb") para ler os bytes exatos sem tradução de quebras de linha. */
        if (!arq || arq != stdin)
        {
            arq = fopen(file_path, "rb");
        }

        /* Caso o arquivo não exista ou não possa ser aberto, informa o erro e encerra o programa. */
        if (!arq)
        {
            printf("Arquivo não encontrado");
            return -1;
        }
    }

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
