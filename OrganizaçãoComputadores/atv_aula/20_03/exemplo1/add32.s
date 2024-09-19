.global _start  #diretiva

number:
    .word 32
    .set h, 1024

add32:
    lw t0, number
    add a0, a0, t0
    jalr zero, ra, 0

_start:         #ponto de entrada do programa
                #(onde o programa começa)
    li a0, 2
    li a1, h
    jal ra, add32

exit:
    li a0, 0
    li a7, 93
    ecall
