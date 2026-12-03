#include <stdio.h>  /* Funções e tipos de entrada/saída: FILE, stdin, fopen, printf */
#include <unistd.h> /* Função isatty e constante STDIN_FILENO para verificar se stdin vem de um terminal */
#include <string.h> /* Função strlen para validar o comprimento do caminho */

/*
 * Resolve e retorna a fonte de entrada (FILE *) para o hexdump.
 * Prioriza dados vindos da entrada padrão (pipe/redirecionamento); caso o programa
 * esteja rodando interativamente no terminal, valida argv[1] e abre o arquivo em modo binário.
 */
FILE *get_file(int argc, char *argv[])
{
    /* Inicializa o ponteiro do fluxo como NULL antes de determinar a origem da leitura. */
    FILE *arq = NULL;

    /*
     * Verifica se o descritor da entrada padrão (STDIN_FILENO) NÃO está associado a um terminal.
     * Quando há pipe (ex: cat arquivo | ./app) ou redirecionamento (< arquivo), isatty retorna 0,
     * então usamos stdin diretamente como fonte de leitura.
     */
    if (!isatty(STDIN_FILENO))
    {
        arq = stdin;
    }
    else
    {
        /* Caso contrário (execução normal no terminal), lê o caminho do arquivo via argumentos. */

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

        /* Caso o arquivo não exista ou não possa ser aberto, informa o erro e retorna NULL. */
        if (!arq)
        {
            printf("Arquivo não encontrado");
            return NULL;
        }
    }

    /* Retorna o fluxo pronto para leitura (stdin ou arquivo aberto). */
    return arq;
}
