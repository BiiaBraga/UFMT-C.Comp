#!/bin/bash

# comentário

for i in 1 2 3 4 5 6 7 8 9 10
do
    d=$(date +%H:%M:%S)
    printf "$d\r"
    sleep 1
done