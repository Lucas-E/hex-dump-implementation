/* Necessário para reconhecer o tipo FILE usado no retorno da função. */
#include <stdio.h>

/*
 * Obtém o fluxo de entrada de onde os bytes serão lidos pelo programa.
 * Se a entrada padrão (stdin) estiver redirecionada (ex: via pipe ou '<'),
 * retorna stdin. Caso contrário, valida os argumentos da linha de comando
 * e abre o arquivo informado em modo de leitura binária ("rb").
 *
 * Parâmetros:
 *   argc - Quantidade de argumentos passados na linha de comando.
 *   argv - Vetor de strings com os argumentos da linha de comando (argv[1] é o caminho do arquivo).
 *
 * Retorno:
 *   Ponteiro FILE* válido (stdin ou arquivo aberto) ou NULL em caso de erro.
 */
FILE *get_file(int argc, char *argv[]);
