#!/bin/bash
read -p "Enter x: " x
read -p "Enter y: " y

if [ "$x" == "$y" ]; then
    echo "Equal"
elif [ "$x" != "$y" ]; then
    echo "Not equal"
fi