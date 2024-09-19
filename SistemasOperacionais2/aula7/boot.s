break.global _start

.equ STACK_SIZE, 4096
#mhartid é o reg. que contem o id da CPU

_start:
csrr t0, mhartid 
bnez t0, park #t0 é igual a zero? se sim, pula para park:

la sp, stack_end  # carra o endereço de stack_end para sp

j entry #pula para entry

park:
    wfi
    j park
.skip STACK_SIZE
stack_end:
