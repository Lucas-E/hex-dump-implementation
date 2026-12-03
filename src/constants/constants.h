/*
 * Guarda de macro para evitar redefinição caso BYTE_SIZE_PER_LINE já tenha
 * sido definido em outro lugar (por exemplo, via flag -D na compilação).
 */
#ifndef BYTE_SIZE_PER_LINE
/* Define a quantidade de bytes lidos e exibidos por linha no hexdump (16 bytes). */
#define BYTE_SIZE_PER_LINE 16
#endif
