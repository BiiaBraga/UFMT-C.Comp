#!/bin/bash

cat=("1f638" "1f639" "if63a" "1f63b" "1f63c")

for i in {1..5}
do
    printf "\U${cat[$i]}"
done