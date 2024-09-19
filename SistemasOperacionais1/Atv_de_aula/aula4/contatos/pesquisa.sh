#!/bin/bash

printf "\nIniciando busca...\n\n"

printf "Insira o nome do contato: "
read nome

if [[ $nome == "" ]]; then
    echo "[ERROR] String de pesquisa não informado!"
    exit 1  #encerra o script
fi

#faz a pesquisa e retorna os resultados
printf "\n\nResultados: \n"
grep -i $nome contatos.txt
