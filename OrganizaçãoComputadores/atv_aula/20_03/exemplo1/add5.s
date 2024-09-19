.global add5

number:
    .word 5

add5:
    lw t0, number
    add a0, a0, t0
    jalr zero, ra, 0