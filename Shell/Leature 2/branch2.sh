#!/bin/bash
read -p "Enter x: " x
read -p "Enter y: " y

if [ "$x" -ge "$y" ]; then
    echo "x is greater or equal to y"
else
    echo "y is greater then x"
fi