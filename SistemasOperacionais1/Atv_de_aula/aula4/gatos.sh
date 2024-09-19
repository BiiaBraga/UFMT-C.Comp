#!/bin/bash

#array de 5 elementos unicode de gatos
cats=("1F638" "1F639" "1F63a" "1f63b" "1F63c")

for emoji in "${cats[@]}"
do
    #U é usado para imprimir um caracter unicode
    printf "\U$emoji\n"
done
