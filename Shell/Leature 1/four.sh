#!/bin/bash
#p : output a prompt before reading
read -rp "Enter first number: " x
read -rp "Enter second number: " y
sum=$((x+y)) #2 () to treat as math expraison $ to evaluate 
echo "sum = " $sum
