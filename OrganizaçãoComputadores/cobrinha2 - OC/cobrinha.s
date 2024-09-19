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
    addi x7, x0, 939    #roxo
    addi x8, x0, 666    #verde claro
    addi x10, x0, 252   #amarelo
    addi x11, x0, 230   #rosa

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

coracao:
    #-----CORAÇÃO-----#  
    #addi x23, x1, 677
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 2
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 32
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, 32
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 31
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, -1
    #sb x9, 0(x23)
    #addi x23, x23, 33
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 1
    #sb x9, 0(x23)
    #addi x23, x23, 31
    #sb x9, 0(x23)

flor:  

    addi x3, x0, 1
    addi x9, x0, 2
    addi x2, x0, 0
    
    startFlor:
        beq x2, x0, imprimeFlor1
        beq x2, x3, imprimeFlor2
        beq x2, x9, imprimeFlor3
        jal x0, borda_cima

    imprimeFlor1:
        addi x23, x1, 183
        jal x0, imprimeFlor

    imprimeFlor2:
        addi x23, x1, 656
        jal x0, imprimeFlor

    imprimeFlor3:
        addi x23, x1, 355
        jal x0, imprimeFlor

imprimeFlor:
    #-----FLOR-----#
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

    addi x2, x2, 1
    jal x0, startFlor
       
borda_cima:
    sb x7, 0(x1)
    addi x1, x1, 1
    addi x17, x17, -1
    bne x17, x0, borda_cima
    addi x17, x0, 32

borda_esquerda:
    sb x7, 0(x1)
    addi x1, x1, 32
    addi x17, x17, -1
    bne x17, x0, borda_esquerda
    addi x17, x0, 32

borda_direita:
    sb x7, 0(x18)
    addi x18, x18, -32
    addi x17, x17, -1
    bne x17, x0, borda_direita
    addi x17, x0, 32
    addi x18, x18, +1023

borda_baixo:
    sb x7, 0(x18)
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
    
    escreve_gameOver:
        #G
        #addi x23, x1, 39
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 29
        #sb x9, 0(x23)
        #addi x23, x23, 3
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, -3
        #sb x9, 0(x23)
        #addi x23, x23, 33
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, -3
        #sb x9, 0(x23)
        #addi x23, x23, 33
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)

        #A
        #addi x23, x1, 43
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, -1
        #sb x9, 0(x23)
        #addi x23, x23, -1
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, -32
        #sb x9, 0(x23)
        #addi x23, x23, 33
        #sb x9, 0(x23)
        
        #M
        #addi x23, x1, 80
        #sb x9, 0(x23)
        #addi x23, x23, -32
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 2
        #sb x9, 0(x23)
        #addi x23, x23, 1
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, -2
        #sb x9, 0(x23)
        #addi x23, x23, -2
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, 32
        #sb x9, 0(x23)
        #addi x23, x23, 4
        #sb x9, 0(x23)
        #addi x23, x23, -32
        #sb x9, 0(x23)
        #addi x23, x23, -32
        #sb x9, 0(x23)

        

        E:
            #beq x2, x4, O
            #addi x23, x1, 54
        E1: 
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, -2
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 30
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)

            #addi x2, x2, 1
            #beq x2, x3, segundoE   #x2 = 1 ->primeiro e já foi, agr e o segundo
            #jal x0, E

        segundoE:
            #addi x23, x1, 370
            #jal x0, E1

            #O
        O:
            #addi x23, x1, 359
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, -1
            #sb x9, 0(x23)
            #addi x23, x23, -1
            #sb x9, 0(x23)

            #V
            #addi x23, x23, 4
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 33
            #sb x9, 0(x23)
            #addi x23, x23, 32
            #sb x9, 0(x23)
            #addi x23, x23, 33
            #sb x9, 0(x23)
            #addi x23, x23, -31
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, -31
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)

            #R
            #addi x23, x23, 135
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, -32
            #sb x9, 0(x23)
            #addi x23, x23, 1
            #sb x9, 0(x23)
            #addi x23, x23, -33
            #sb x9, 0(x23)
            #addi x23, x23, 2
            #sb x9, 0(x23)

    escreve_score:

        #S
        addi x23, x1, 260
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 29
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)

        #C
        addi x23, x1, 268
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)

        #O
        addi x23, x1, 270
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 32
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
        addi x23, x23, -32
        sb x11, 0(x23)
        addi x23, x23, -32
        sb x11, 0(x23)
        addi x23, x23, -32
        sb x11, 0(x23)
        addi x23, x23, -32
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)
        addi x23, x23, -1
        sb x11, 0(x23)

        #R
        addi x23, x1, 404
        sb x11, 0(x23)
        addi x23, x23, -32
        sb x11, 0(x23)
        addi x23, x23, -32
        sb x11, 0(x23)
        addi x23, x23, -32
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, -33
        sb x11, 0(x23)
        addi x23, x23, 2
        sb x11, 0(x23)

        #E
        addi x23, x1, 280
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, -2
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 30
        sb x11, 0(x23)
        addi x23, x23, 32
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)
        addi x23, x23, 1
        sb x11, 0(x23)

pontuacao: 
    
    #CONTADOR 
    addi x2, x0, 0  

    #NUMEROS
    addi x3, x0, 1
    addi x4, x0, 2
    addi x5, x0, 3
    addi x13, x0, 4
    addi x14, x0, 5
    addi x15, x0, 6
    addi x16, x0, 7
    addi x17, x0, 8
    addi x18, x0, 9
    
    startImpressao:
        beq x2, x0, imprimeUnidade
        beq x2, x3, imprimeDezena
        beq x2, x4, imprimeCentena
        jal x0, end

imprimeUnidade:
    addi x23, x1, 693
    beq x19, x0, imprime0
    beq x19, x3, imprime1
    beq x19, x4, imprime2
    beq x19, x5, imprime3
    beq x19, x13, imprime4
    beq x19, x14, imprime5
    beq x19, x15, imprime6
    beq x19, x16, imprime7
    beq x19, x17, imprime8
    beq x19, x18, imprime9

imprimeDezena:
    addi x23, x1, 687
    beq x20, x0, imprime0
    beq x20, x3, imprime1
    beq x20, x4, imprime2
    beq x20, x5, imprime3
    beq x20, x13, imprime4
    beq x20, x14, imprime5
    beq x20, x15, imprime6
    beq x20, x16, imprime7
    beq x20, x17, imprime8
    beq x20, x18, imprime9

imprimeCentena:
    addi x23, x1, 681
    beq x21, x0, imprime0
    beq x21, x3, imprime1
    beq x21, x4, imprime2
    beq x21, x5, imprime3
    beq x21, x13, imprime4
    beq x21, x14, imprime5
    beq x21, x15, imprime6
    beq x21, x16, imprime7
    beq x21, x17, imprime8
    beq x21, x18, imprime9

imprime0:
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

imprime1:
    addi x23, x23, 64
    sb x10, 0(x23)
    addi x23, x23, -31
    sb x10, 0(x23)
    addi x23, x23, -31
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

imprime2:
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

imprime3:
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, 34
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

imprime4:
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, 96
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

imprime5:
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 29
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    
    addi x2, x2, 1
    jal x0, startImpressao

imprime6:
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 29
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

imprime7:
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    
    
    addi x2, x2, 1
    jal x0, startImpressao

imprime8:
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 31
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -33
    sb x10, 0(x23)
    addi x23, x23, 64
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

imprime9:
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 1
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -32
    sb x10, 0(x23)
    addi x23, x23, 67
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, 32
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)
    addi x23, x23, -1
    sb x10, 0(x23)

    addi x2, x2, 1
    jal x0, startImpressao

end:
    #-----IMPRIME GAME OVER NO TERMINAL-----#
    lui x31, 0xc0000
    addi x19, x0, 80
    sb x19, 0(x31) 
    addi x19, x0, 69
    sb x19, 0(x31) 
    addi x19, x0, 82
    sb x19, 0(x31) 
    addi x19, x0, 68
    sb x19, 0(x31) 
    addi x19, x0, 69
    sb x19, 0(x31) 
    addi x19, x0, 85
    sb x19, 0(x31)
