.global ola
.global write
.global sleep

ola:
    li a7, 1  #id da chamada ola
    ecall  # exceção síncrona
    ret

write:
    # a0:  endereço da string
    # a1:  qtde de bytes a ser impressa
    li a7, 2 #id da chamada write  a7 <- 2
    ecall 
    ret

sleep:
    li a7, 3
    ecall
    ret