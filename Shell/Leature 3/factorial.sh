#!/bin/bash
#check if pram count less then 1 or more then 1.
if (($# < 1)) || [ "$#" -gt 1 ]; # enterend pram count

then

  echo "Usage: bash $0 number" # $0 file name.

  exit

fi

counter=$1 # first pram

factorial=1

while ((counter > 0)); do

  factorial=$((factorial * counter))

  counter=$((counter - 1))

done



echo $factorial