#!/bin/bash

printf "\nNome: "
read nome  #variavel que guarda o nome
printf "Telefone: "
read fone  #variavel que guarda o telefone

#Insere novo contato no final do arquivo
printf "$nome \t --> \t $fone\n" >> contatos.txt

#ordena a lista de contatos
sort contatos.txt > tmp.txt
mv tmp.txt contatos.txt