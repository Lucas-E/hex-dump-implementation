# Hexdump Implementation in C

Implementação simples em linguagem C de um utilitário de **hexdump** (similar ao comando `hexdump -C` do Unix/Linux). O programa lê qualquer arquivo em modo binário e exibe seu conteúdo no terminal em três colunas:

1. **Offset (deslocamento):** posição inicial de cada bloco de bytes no arquivo, exibida em hexadecimal com 8 dígitos.
2. **Representação Hexadecimal:** valores de até 16 bytes por linha em base hexadecimal (`00` a `ff`), separados em dois grupos de 8 bytes.
3. **Representação ASCII:** caracteres legíveis correspondentes aos bytes lidos; bytes não imprimíveis (como quebras de linha `\n` ou bytes nulos `\0`) são representados por `.`.

---

## Estrutura do Repositório

```text
hexdump-implementation/
├── main.c                     # Ponto de entrada: valida argumentos, abre e fecha o arquivo
├── constants/
│   └── constants.h            # Define a constante BYTE_SIZE_PER_LINE (16 bytes por linha)
├── hex-dumper/
│   ├── hex-dumper.h           # Cabeçalho com a assinatura da função hex_dumper()
│   └── hex-dumper.c           # Implementação da leitura binária e formatação do dump
├── teste.txt                  # Arquivo de texto de exemplo para testes
└── README.md                  # Documentação do projeto
```

---

## Como Funciona

### 1. Entrada e Validação (`main.c`)
- Verifica se exatamente um argumento (o caminho do arquivo) foi fornecido na linha de comando (`argc == 2`) e se não está vazio.
- Abre o arquivo informado em modo leitura binária (`"rb"`), garantindo que os bytes sejam lidos exatamente como estão armazenados em disco.
- Chama a função `hex_dumper(arq)` e, ao final, libera o recurso fechando o arquivo com `fclose(arq)`.

### 2. Configuração (`constants/constants.h`)
- Define a macro `BYTE_SIZE_PER_LINE` com o valor `16`, utilizando guarda `#ifndef` para permitir sobrescrita em tempo de compilação (por exemplo, `-DBYTE_SIZE_PER_LINE=8`).

### 3. Leitura e Formatação (`hex-dumper/hex-dumper.c`)
- Aloca um buffer de `unsigned char` com tamanho `BYTE_SIZE_PER_LINE`. O uso de `unsigned char` evita extensão de sinal ao converter bytes com valores acima de `127` para hexadecimal.
- Usa `fread()` em um laço `while` para ler blocos sucessivos de até 16 bytes até alcançar o fim do arquivo (`EOF`).
- Para cada bloco lido:
  - Imprime o `offset` atual com `printf("%08zx  ", offset)`.
  - Exibe cada byte em hexadecimal com 2 dígitos (`%02x `), inserindo um espaço extra após o 8º byte (índice `7`) para facilitar a leitura visual.
  - Percorre novamente o buffer usando `isprint()` (da biblioteca `<ctype.h>`) para imprimir o caractere ASCII correspondente ou `.` caso não seja imprimível.
  - Incrementa o `offset` em `BYTE_SIZE_PER_LINE` para a próxima linha.

---

## Pré-requisitos

- Compilador C compatível com C99 ou superior (`gcc` ou `clang`).

---

## Como Compilar e Executar

### Compilação

No diretório raiz do projeto, execute:

```bash
gcc main.c hex-dumper/hex-dumper.c -o app
```

Ou utilizando `clang`:

```bash
clang main.c hex-dumper/hex-dumper.c -o app
```

> **Dica:** você pode alterar a quantidade de bytes por linha em tempo de compilação usando a flag `-D`:
> ```bash
> gcc -DBYTE_SIZE_PER_LINE=8 main.c hex-dumper/hex-dumper.c -o app
> ```

### Execução

Passe o caminho do arquivo desejado como argumento:

```bash
./app teste.txt
```

---

## Exemplo de Saída

Executando `./app teste.txt`:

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

## Tratamento de Erros

| Cenário | Comportamento | Código de Retorno |
| :--- | :--- | :---: |
| Nenhum argumento ou argumentos extras | Imprime `O path do arquivo deve ser especificado` | `-1` |
| Caminho vazio (`""`) | Imprime `O path do arquivo deve ser especificado` | `-1` |
| Arquivo inexistente ou sem permissão de leitura | Imprime `Arquivo não encontrado` | `-1` |
| Execução concluída com sucesso | Exibe o hexdump no terminal | `0` |
