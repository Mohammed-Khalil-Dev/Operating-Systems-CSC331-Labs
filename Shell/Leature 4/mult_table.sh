#!/bin/bash
if (( $# != 1 )); then

  echo "Syntax Error - input only one argement"

  echo ">> Enter the number as a parameter to print its multiplication table"

  exit 1

fi

n=$1

echo "Multiplication table for $n:"

echo "=========================="

i=1

while [ $i -le 10 ]; do

  echo "$n * $i = $((i * n))"
  # printf "%2d * %2d = %3d\n" $n $i $(($i * $n)) # C command function?

  i=$((i + 1))

done