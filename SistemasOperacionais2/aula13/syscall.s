.global ola
.global write

ola:
    li a7, 1 #id da chamada ola
    ecall
    ret

write:
    #a0 -> endereço da string
    #a1 -> qtd de bytes a ser impressa
    li a7, 2 #id da chamada write
    ecall
    ret
    