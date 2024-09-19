.global _start

_start:
la a0, 2
jal ra, add5     #Invia a rotina add5

exit: 
    li a0, 0
    li a7, 93
    ecall