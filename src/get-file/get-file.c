#include <stdio.h>
#include <unistd.h>
#include <string.h> /* Função strlen para validar o comprimento do caminho */

FILE *get_file(int argc, char *argv[])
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
            return NULL;
        }

        /* Obtém o caminho do arquivo informado pelo usuário na linha de comando. */
        char *file_path = argv[1];

        /* Verifica se o argumento informado não é uma string vazia. */
        if (strlen(file_path) == 0)
        {
            printf("O path do arquivo deve ser especificado");
            return NULL;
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
            return NULL;
        }
    }
    return arq;
}