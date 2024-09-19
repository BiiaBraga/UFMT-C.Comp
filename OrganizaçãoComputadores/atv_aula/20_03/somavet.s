.section .data
.section .text
.globl _start

_start:
    la a0, vector
    li a1, 5
    call substitui

    li a0, 0
    li a7, 93
    ecall

substitui:
    li t0, 0
    
loop:
    bge t0, a1, end_substituir
    lw t1, 0(a0)
    andi t2, t1, 1
    beqz t2, par
    li t1, 1
    j continua
    
par:
    li t1, 0
    
continua:
    sw t1, 0(a0)    
    addi t0, t0, 1
    addi a0, a0, 4
    j loop

end_substituir:
    ret

vector: .word 1, 2, 3, 4, 5