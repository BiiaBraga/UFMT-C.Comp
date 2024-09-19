.global strlen

# 1. Cria rotina strlen()-------------------------------------

strlen:
    mv t0, a0           #argumento de entrada em a0
    loop:
        lb t1, 0(a0)
        beqz t1, end
        addi a0, a0, 1
        j loop          #pseudo jumo: jal zero, loop
    end:
        sub a0, a0, t0  #retorno em a0
        ret

# 2. Invica a rotina strlen()---------------------------------

# 2.1. Preparar argumento
la a0, msg
# 2.2 Invocar strlen
jal strlen              #pseudo jump: jal ra, strlen

# 3. Invoca a syscall exit(0)----------------------------------
li a0,0
li a7, 93
ecall                   #chama o SO


msg:
    .string "Ola"