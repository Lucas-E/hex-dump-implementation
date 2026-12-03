# Hexdump Implementation in C

Implementação simples em linguagem C de um utilitário de **hexdump** (similar ao comando `hexdump -C` do Unix/Linux). O programa lê dados em modo binário — seja a partir de um arquivo informado via linha de comando ou da entrada padrão (`stdin`) via *pipe*/redirecionamento — e exibe seu conteúdo no terminal em três colunas:

1. **Offset (deslocamento):** posição inicial de cada bloco de bytes na entrada, exibida em hexadecimal com 8 dígitos.
2. **Representação Hexadecimal:** valores de até 16 bytes por linha em base hexadecimal (`00` a `ff`), separados em dois grupos de 8 bytes.
3. **Representação ASCII:** caracteres legíveis correspondentes aos bytes lidos; bytes não imprimíveis (como quebras de linha `\n` ou bytes nulos `\0`) são representados por `.`.

---

## Estrutura do Repositório

```text
hexdump-implementation/
├── Makefile                       # Automação da compilação (gera o binário em build/app)
├── src/
│   ├── main.c                     # Ponto de entrada: obtém o fluxo, chama hex_dumper() e libera o arquivo
│   ├── constants/
│   │   └── constants.h            # Define a constante BYTE_SIZE_PER_LINE (16 bytes por linha)
│   ├── get-file/
│   │   ├── get-file.h             # Cabeçalho com a assinatura da função get_file()
│   │   └── get-file.c             # Detecta stdin (pipe/redirecionamento) ou valida e abre arquivo via CLI
│   └── hex-dumper/
│       ├── hex-dumper.h           # Cabeçalho com a assinatura da função hex_dumper()
│       └── hex-dumper.c           # Implementação da leitura binária e formatação do dump
├── teste.txt                      # Arquivo de texto de exemplo para testes
└── README.md                      # Documentação do projeto
```

---

## Como Funciona

### 1. Ponto de Entrada (`src/main.c`)
- Chama `get_file(argc, argv)` para resolver a fonte de leitura (`stdin` ou ponteiro `FILE *` para o arquivo informado).
- Delega a leitura e formatação dos bytes para `hex_dumper(arq)`.
- Ao final, chama `fclose(arq)` apenas se `arq != stdin`, liberando o descritor de arquivo sem fechar o fluxo de entrada padrão.

### 2. Resolução da Entrada (`src/get-file/get-file.c`)
- Verifica com `isatty(STDIN_FILENO)` (de `<unistd.h>`) se a entrada padrão está conectada a um terminal:
  - Se **não** estiver (ex.: *pipe* `|` ou redirecionamento `<`), retorna `stdin` diretamente.
  - Caso contrário, valida se exatamente um argumento foi informado (`argc == 2`), confere se o caminho não é vazio (`strlen(file_path) == 0`) e abre o arquivo em modo leitura binária (`"rb"`), garantindo que os bytes sejam lidos exatamente como estão armazenados em disco.
- Em caso de argumento inválido ou falha ao abrir o arquivo, exibe uma mensagem informativa e retorna `NULL`.

### 3. Configuração (`src/constants/constants.h`)
- Define a macro `BYTE_SIZE_PER_LINE` com o valor `16`, utilizando guarda `#ifndef` para permitir sobrescrita em tempo de compilação (por exemplo, `-DBYTE_SIZE_PER_LINE=8`).

### 4. Leitura e Formatação (`src/hex-dumper/hex-dumper.c`)
- Aloca um buffer de `unsigned char` com tamanho `BYTE_SIZE_PER_LINE`. O uso de `unsigned char` evita extensão de sinal ao converter bytes com valores acima de `127` para hexadecimal.
- Usa `fread()` em um laço `while` para ler blocos sucessivos de até 16 bytes até alcançar o fim do fluxo (`EOF`).
- Para cada bloco lido:
  - Imprime o `offset` atual com `printf("%08zx  ", offset)`.
  - Exibe cada byte em hexadecimal com 2 dígitos (`%02x `), inserindo um espaço extra após o 8º byte (índice `7`) para facilitar a leitura visual.
  - Percorre novamente o buffer usando `isprint()` (da biblioteca `<ctype.h>`) para imprimir o caractere ASCII correspondente ou `.` caso não seja imprimível.
  - Incrementa o `offset` em `BYTE_SIZE_PER_LINE` para a próxima linha.

---

## Pré-requisitos

- Compilador C compatível com C11 (`clang` — padrão do `Makefile` — ou `gcc`).
- `make` para utilizar o `Makefile` do projeto.
- Ambiente POSIX (Linux/macOS) devido ao uso de `<unistd.h>` (`isatty` e `STDIN_FILENO`).

---

## Como Compilar e Executar

### Compilação com `Makefile` (recomendado)

No diretório raiz do projeto, execute:

```bash
make
```

O `Makefile` compila automaticamente todos os arquivos `.c` dentro de `src/` (espelhando a estrutura de pastas em `build/`) com `clang`, padrão C11, otimização `-O2`, símbolos de debug `-g` e flags rigorosas de avisos (`-Wall -Wextra -Werror -Wpedantic -Wconversion -Wsign-conversion`), gerando o executável em `build/app`.

Outros alvos disponíveis:

```bash
make run     # Compila (se necessário) e executa ./build/app
make clean   # Remove a pasta build/ (objetos e executável)
make CC=gcc  # Compila usando gcc no lugar de clang
```

### Compilação manual

Caso prefira compilar sem o `Makefile`:

```bash
mkdir -p build
clang -std=c11 src/main.c src/get-file/get-file.c src/hex-dumper/hex-dumper.c -o build/app
```

> **Dica:** você pode alterar a quantidade de bytes por linha em tempo de compilação usando a flag `-D`:
> ```bash
> clang -std=c11 -DBYTE_SIZE_PER_LINE=8 src/main.c src/get-file/get-file.c src/hex-dumper/hex-dumper.c -o build/app
> ```

### Execução

**1. Passando o caminho de um arquivo como argumento:**

```bash
./build/app teste.txt
```

**2. Lendo da entrada padrão (`stdin`) via *pipe*:**

```bash
cat teste.txt | ./build/app
echo "Hello, world!" | ./build/app
```

**3. Lendo via redirecionamento de entrada:**

```bash
./build/app < teste.txt
```

---

## Exemplo de Saída

Executando `./build/app teste.txt` (ou `cat teste.txt | ./build/app`):

```text
00000000  74 65 73 74 65 0a 74 65  73 74 65 0a 74 65 73 74  teste.teste.test

00000010  65 0a 74 65 73 74 65 0a  74 65 73 74 65 0a 74 65  e.teste.teste.te

00000020  73 74 65 0a 74 65 73 74  65 0a 74 65 73 74 65 0a  ste.teste.teste.

00000030  74 65 73 74 65 0a 74 65  73 74 65 0a 74 65 73 74  teste.teste.test

00000040  65 0a 74 65 73 74 65 0a  74 65 73 74 65 0a 74 65  e.teste.teste.te

00000050  73 74 65 0a 74 65 73 74  65 0a 74 65 73 74 65 0a  ste.teste.teste.

00000060  74 65 73 74 65 0a 74 65  73 74 65 0a 74 65 73 74  teste.teste.test

00000070  65 0a 74 65 73 74 65 0a   e.teste.
```

Neste exemplo:
- `74 65 73 74 65` representa a palavra `teste` em ASCII;
- `0a` representa a quebra de linha (`\n`), exibida como `.` na coluna ASCII.

---

## Comportamento de Entrada e Tratamento de Erros (`get_file`)

| Cenário | Comportamento | Retorno de `get_file()` |
| :--- | :--- | :---: |
| Entrada via *pipe* ou redirecionamento (`stdin`) | Lê diretamente da entrada padrão | `stdin` |
| Caminho de arquivo válido informado em `argv[1]` | Abre o arquivo em modo binário (`"rb"`) e exibe o hexdump | `FILE *` válido |
| Nenhum argumento ou argumentos extras (sem `stdin`) | Imprime `O path do arquivo deve ser especificado` | `NULL` |
| Caminho vazio (`""`) | Imprime `O path do arquivo deve ser especificado` | `NULL` |
| Arquivo inexistente ou sem permissão de leitura | Imprime `Arquivo não encontrado` | `NULL` |
