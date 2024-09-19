#implementar e invocar a seguinte rotina:
#void substituir(int *vetor, int tamanho)

.global _start
.text

#
substituir: 
    li t0, 0

loop:
    lw t1, 0(a0)
    rem t2, t1, 2      # verifica se é par ou ímpar
    beqz t2, par        # se for par, vá para a etiqueta 'par'
    # se for ímpar
    sub t1, t1, 1      # subtrai 1 para torná-lo ímpar
    j store

par:
    # se for par
    li t1, 0           # substitui por 0

store:
    sw t1, 0(a0)       # armazena o novo valor no vetor
    addi a0, a0, 4
    addi a1, a1, -1
    bnez a1, loop      # condição de parada
    ret

_start:
    la a0, vetor
    li a1, 5
    jal substituir      # chamada para substituir

exit:
    la a0, 0
    li a7, 93
    ecall

.data
vetor: .word 1, 2, 3, 4, 5

.global _start

#fill_vector:
    li t0, 0
    li t1, 1

#teste 
_start:
    #invocar a rotina fill_vector

exit:
    la a0, 0
    li a7, 93
    ecall

.data
vetor: .word 1, 2, 3, 4, 5