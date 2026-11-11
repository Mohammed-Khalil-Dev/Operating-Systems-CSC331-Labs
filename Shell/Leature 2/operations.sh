#!/bin/bash
read -p "Enter the first number: " x
read -p "Enter the second number: " y

add=$((x + y))
sub=$((x - y))
mul=$((x * y))
div=$((x / y))
mod=$((x % y))

echo "Sum     :$add"
echo "Sub     :$sub"
echo "Mul     :$mul"
echo "Div     :$div"
echo "Mod     :$mod"