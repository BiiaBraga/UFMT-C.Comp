#!/bin/bash

#array de 5 elementos unicode de gatos
fases=( "1F311"  #lua nova
        "1F312"  #lua crescente
        "1F313"  #lua cheia
        "1f314"  #lua minguante
        "1F315"  #lua nova
        "1F316"  #lua crescente
        "1F317"  #lua cheia
        "1F318") #lua minguante

while true; do   #loop infinito
    for lua in "${fases[@]}"
    do
        #U é usado para imprimir um caracter unicode
        printf "\r\U$lua"
        sleep 0.15
    done
done
