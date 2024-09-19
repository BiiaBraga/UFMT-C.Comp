.global main

main:

    #-----ZERAR BITMAP-----#
    addi x1, x0, 0x7ff 
    addi x1, x1, 0x401
    addi x2, x1, 1024
    addi x3, x1, 0
    loop1:
    sb x0, 0(x3)
    addi x3, x3, 1
    blt x3, x2, loop1

    #-----TECLADO-----#
    lui x4, 0xb0000    #teclado/controle
    addi x5, x4, 1    #dados teclado
    addi x1, x0, 0x7ff 
    addi x1, x1, 0x401

    #-----CORES------#
    addi x6, x0, 255    #branco
    addi x7, x0, 252    #amarelo
    addi x8, x0, 666    #verde claro
    addi x9, x0, 224    #vermelho
    addi x10, x0, 939   #roxo
    addi x11, x0, 230   #rosa
    addi x26, x0, 348   #verde

    #-----PLAYER-----#
    addi x12, x1, 48    #player
    sb x6, 0(x12)       #coloriu de branco

    #-----TECLAS-----#
    addi x13, x0, 0x77  #W 
    addi x14, x0, 0x61  #A
    addi x15, x0, 0x73  #S
    addi x16, x0, 0x64  #D

    #-----BORDAS-----#
    addi x17, x0, 32  
    addi x18, x1, 1023

    #-----PONTOS-----#
    addi x19, x0, 0     #unidade
    addi x20, x0, 0     #dezena
    addi x21, x0, 0     #centena
    addi x22, x0, 10    #10

    #-----TRIANGULO-----#
    addi x23, x1, 360
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, 2
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, 4
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, 6
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, 8
    sb x10, 0(x23)

    #-----CORAÇÃO-----#  
    addi x23, x1, 690
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 2
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 31
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, 33
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 31
    sb x9, 0(x23)

    #-----FLOR-----#
    addi x23, x1, 150
    sb x11, 0(x23)
    addi x23, x23, 2
    sb x11, 0(x23)
    addi x23, x23, 2
    sb x11, 0(x23)
    addi x23, x23, 32
    sb x11, 0(x23)
    addi x23, x23, -1
    sb x11, 0(x23)
    addi x23, x23, -1
    sb x11, 0(x23)
    addi x23, x23, -1
    sb x11, 0(x23)
    addi x23, x23, -1
    sb x11, 0(x23)
    addi x23, x23, 32
    sb x11, 0(x23)
    addi x23, x23, 1
    sb x11, 0(x23)
    addi x23, x23, 1
    sb x11, 0(x23)
    addi x23, x23, 1
    sb x11, 0(x23)
    addi x23, x23, 1
    sb x11, 0(x23)
    addi x23, x23, 31
    sb x11, 0(x23)
    addi x23, x23, -1
    sb x11, 0(x23)
    addi x23, x23, -1
    sb x11, 0(x23)
    addi x23, x23, 33
    sb x8, 0(x23)
    addi x23, x23, 32
    sb x8, 0(x23)
    addi x23, x23, 1
    sb x8, 0(x23)
    addi x23, x23, 32
    sb x8, 0(x23)
    addi x23, x23, -1
    sb x8, 0(x23)
    addi x23, x23, 32
    sb x8, 0(x23)
    addi x23, x23, -1
    sb x8, 0(x23)
    addi x23, x23, 33
    sb x8, 0(x23)
    addi x23, x23, 32
    sb x8, 0(x23)

    #-----TARTARUGA-----#
    addi x23, x1, 868
    sb x8, 0(x23)
    addi x23, x23, -32
    sb x8, 0(x23)
    addi x23, x23, 1
    sb x8, 0(x23)
    addi x23, x23, 1
    sb x8, 0(x23)
    addi x23, x23, 1
    sb x8, 0(x23)
    addi x23, x23, 1
    sb x8, 0(x23)
    addi x23, x23, 32
    sb x8, 0(x23)
    addi x23, x23, -31
    sb x8, 0(x23)
    addi x23, x23, -32
    sb x8, 0(x23)
    addi x23, x23, -32
    sb x8, 0(x23)
    addi x23, x23, -32
    sb x8, 0(x23)
    addi x23, x23, 1
    sb x8, 0(x23)
    addi x23, x23, 33
    sb x8, 0(x23)
    addi x23, x23, 32
    sb x8, 0(x23)
    addi x23, x23, -1
    sb x8, 0(x23)
    addi x23, x23, 32
    sb x8, 0(x23)
    addi x23, x23, -34
    sb x26, 0(x23)
    addi x23, x23, -1
    sb x26, 0(x23)
    addi x23, x23, -1
    sb x26, 0(x23)
    addi x23, x23, -1
    sb x26, 0(x23)
    addi x23, x23, -1
    sb x26, 0(x23)
    addi x23, x23, -1
    sb x26, 0(x23)
    addi x23, x23, -31
    sb x26, 0(x23)
    addi x23, x23, 1
    sb x26, 0(x23)
    addi x23, x23, 1
    sb x26, 0(x23)
    addi x23, x23, 1
    sb x26, 0(x23)
    addi x23, x23, 1
    sb x26, 0(x23)
    addi x23, x23, -33
    sb x26, 0(x23)
    addi x23, x23, -1
    sb x26, 0(x23)
    addi x23, x23, -1
    sb x26, 0(x23)
    addi x23, x23, -31
    sb x26, 0(x23)
       
borda_cima:
    sb x8, 0(x1)
    addi x1, x1, 1
    addi x17, x17, -1
    bne x17, x0, borda_cima
    addi x17, x0, 32

borda_esquerda:
    sb x8, 0(x1)
    addi x1, x1, 32
    addi x17, x17, -1
    bne x17, x0, borda_esquerda
    addi x17, x0, 32

borda_direita:
    sb x8, 0(x18)
    addi x18, x18, -32
    addi x17, x17, -1
    bne x17, x0, borda_direita
    addi x17, x0, 32
    addi x18, x18, +1023

borda_baixo:
    sb x8, 0(x18)
    addi x18, x18, -1
    addi x17, x17, -1
    bne x17, x0, borda_baixo

flag:
    lb x24, 0(x4)
    beq x24, x0, flag
    sb x0, 0(x4)       #limpa bit leitura
    lb x24, 0(x5)

    #-----LOOP A ESPERA DE UMA TECLA DE INTERESSE-----#
    beq x24, x13, up
    beq x24, x14, left
    beq x24, x15, down
    beq x24, x16, right
    jal x0, flag

up:
    addi x12, x12, -32
    lb x25, 0(x12)
    sb x6, 0(x12)
    bne x25, x0, game_over
    addi x19, x19, 1
    jal x0, calcula_pontuacao

left:
    addi x12, x12, -1
    lb x25, 0(x12)
    sb x6, 0(x12)
    bne x25, x0, game_over
    addi x19, x19, 1
    jal x0, calcula_pontuacao

down:
    addi x12, x12, +32
    lb x25, 0(x12)
    sb x6, 0(x12)
    bne x25, x0, game_over
    addi x19, x19, 1
    jal x0, calcula_pontuacao
   

right:
    addi x12, x12, +1
    lb x25, 0(x12)
    sb x6, 0(x12)
    bne x25, x0, game_over
    addi x19, x19, 1
    jal x0, calcula_pontuacao

calcula_pontuacao:
    bne x19, x22, flag
    addi x20, x20, 1
    addi x19, x0, 0
    bne x20, x22, flag
    addi x21, x21, 1
    addi x20, x0, 0
    jal x0, flag

game_over:
    #-----GAME OVER-----#

    #-----ZERAR BITMAP-----#
    addi x1, x0, 0x7ff 
    addi x1, x1, 0x401
    addi x2, x1, 1024
    addi x3, x1, 0
    loop2:
    sb x0, 0(x3)
    addi x3, x3, 1
    blt x3, x2, loop2

    addi x1, x0, 0x7ff 
    addi x1, x1, 0x401
    
    #G
    addi x23, x1, 103
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 29
    sb x9, 0(x23)
    addi x23, x23, 3
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, -3
    sb x9, 0(x23)
    addi x23, x23, 33
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, -3
    sb x9, 0(x23)
    addi x23, x23, 33
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)

    #A
    addi x23, x1, 107
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, 33
    sb x9, 0(x23)
    
    #M
    addi x23, x1, 144
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 2
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, -2
    sb x9, 0(x23)
    addi x23, x23, -2
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 4
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)

    #E
    addi x23, x1, 118
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, -2
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 30
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)

    #O
    addi x23, x1, 423
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)

    #V
    addi x23, x23, 4
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 33
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 33
    sb x9, 0(x23)
    addi x23, x23, -31
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -31
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)

    #E
    addi x23, x23, 4
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 2
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, -1
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)

    #R
    addi x23, x23, 2
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, -32
    sb x9, 0(x23)
    addi x23, x23, 1
    sb x9, 0(x23)
    addi x23, x23, -33
    sb x9, 0(x23)
    addi x23, x23, 2
    sb x9, 0(x23)

    #-----PONTUAÇÃO-----#
    addi x19, x19, 48
    addi x20, x20, 48
    addi x21, x21, 48

    #imprime score no terminal
    lui x9, 0xc0000

    addi x26, x0, 58    #:
    addi x27, x0, 83    #S
    addi x28, x0, 99    #c
    addi x29, x0, 111   #o
    addi x30, x0, 114   #r
    addi x31, x0, 101   #e
    
    sb x27, 0(x9)
    sb x28, 0(x9)
    sb x29, 0(x9)
    sb x30, 0(x9)
    sb x31, 0(x9)
    sb x26, 0(x9)

    sb x21, 0(x9)
    sb x20, 0(x9)
    sb x19, 0(x9)

    #primeira flor
    addi x23, x1, 707
    addi x27, x0, 4

    florzinhas:
        beq x27, x0, bordas
        addi x27, x27, -1
        jal x0, flor

    flor:
        sb x11, 0(x23)
        addi x23, x23, 2
        sb x11, 0(x23)
        addi x23, x23, 2
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 31
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, 33
        sb x8, 0(x23)
        addi x23, x23, 32
        sb x8, 0(x23)
        addi x23, x23, 1
        sb x8, 0(x23)
        addi x23, x23, 32
        sb x8, 0(x23)
        addi x23, x23, -1
        sb x8, 0(x23)
        addi x23, x23, 32
        sb x8, 0(x23)
        addi x23, x23, -1
        sb x8, 0(x23)
        addi x23, x23, 33
        sb x8, 0(x23)
        addi x23, x23, 32
        sb x8, 0(x23)
        addi x23, x23, -286

        addi x23, x23, 3
        jal x0, florzinhas

    bordas:
        #-----BORDAS-----#
        addi x17, x0, 32  
        addi x18, x1, 1023
    
    borda_cima2:
        sb x10, 0(x1)
        addi x1, x1, 1
        addi x17, x17, -1
        bne x17, x0, borda_cima2
        addi x17, x0, 32

    borda_esquerda2:
        sb x10, 0(x1)
        addi x1, x1, 32
        addi x17, x17, -1
        bne x17, x0, borda_esquerda2
        addi x17, x0, 32

    borda_direita2:
        sb x10, 0(x18)
        addi x18, x18, -32
        addi x17, x17, -1
        bne x17, x0, borda_direita2
        addi x17, x0, 32
        addi x18, x18, +1023

    borda_baixo2:
        sb x10, 0(x18)
        addi x18, x18, -1
        addi x17, x17, -1
        bne x17, x0, borda_baixo2    

    