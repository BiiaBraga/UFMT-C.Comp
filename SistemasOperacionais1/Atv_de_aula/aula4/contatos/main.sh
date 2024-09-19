#!/bin/bash

while true; do
    clear

    printf "\n\nO Fabuloso Gestor de Contatos - powered by AI\n"
    printf "......................................\n\n"

    nContatos=$(wc -l < contatos.txt)
    printf "Você tem %d contatos\n\n" $nContatos

    printf "Insira alguma das opções abaixo: \n"
    printf "1 - Novo contato\n"
    printf "2 - Pesquisar contato\n"
    printf "3 - Listar Contatos\n"
    printf "4 - Sair\n\n"

    read opcao

    case $opcao in
        1) ./novo.sh ;;
        2) ./pesquisa.sh ;;
        3) cat contatos.txt ;;
        4) exit ;;
        *) echo "Opção inválida" ;;
    esac 
    read -p "Precione Enter para continuar!"
done
