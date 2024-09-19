# Programa para imprimir uma string em RISC-V usando syscall write

.section .data
string:
    .string "Hello!\n"

.section .text
.globl _start

_start:
    # Carrega o endereço da string em a1 (destinado para argumento de write)
    la a1, string

    # Carrega o comprimento da string em a2
    li a2, 16         # Comprimento da string (ajuste conforme necessário)

    # Carrega o descritor de arquivo (stdout) em a0
    li a0, 1          # Descritor de arquivo padrão (stdout)

    # Chama a syscall para write
    li a7, 64         # Código da syscall para write
    ecall             # Chama a syscall

    # Chama a syscall para sair do programa
    li a7, 93         # Código da syscall para exit
    li a0, 0          # Código de saída 0 (sem erros)
    ecall             # Chama a syscall