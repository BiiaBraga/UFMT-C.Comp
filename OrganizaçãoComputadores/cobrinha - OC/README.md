# Compilação para Emulsiv

Exemplo com Makefile de como compilar código em assembly para o simulador Emulsiv. O simulador aceita arquivos no format HEX.

O que é o formato HEX?
- É um formato de arquivo de texto que representa dados binários em uma forma legível para humanos. Cada linha do arquivo contém um número de 32 bits em hexadecimal.

Compilador: `riscv64-unknown-elf-gcc`

Para instalar o toolchain:
```bash
sudo apt install gcc-riscv64-unknown-elf
```