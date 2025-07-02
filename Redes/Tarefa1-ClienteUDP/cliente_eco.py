from socket import *
import sys

if len(sys.argv) < 3:
    print(f'Uso: python3 {sys.argv[0]} ')
    sys.exit(1)

sever_addr = (sys.argv[1], int(sys.argv[2]))
sock = socket(AF_INET, SOCK_DGRAM)

try:
    while True:
        print('Insira uma das opções abaixo:\n\n')
        print('1.RESOLVE\n')
        print('2.INFO\n')
        print('3.INSERT\n')
        print('4.LIST\n\n')

        msg=input()
        if(msg == "1"):
            msg += " " + input("Digite o nome do cliente: ")

        elif(msg == "2"):
            print('INFO:\n')
            pass

        elif(msg == "3"):
            print('LIST:\n')
            pass

        elif(msg == "4"):
            msg += " " + input("Digite um nome: ")

        else:
            print("Opcao inexistente\n")
            continue
        
        sock.sendto(msg.encode(), sever_addr)
        msg, _ =sock.recvfrom(1024)
        print(msg.decode() + "\n")
            
except KeyboardInterrupt:
    print('Cliente encerrado')
finally:
    sock.close()