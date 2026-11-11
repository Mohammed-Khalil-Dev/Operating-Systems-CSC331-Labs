#!/bin/bash
read -p "Enter x: " x
read -p "Enter y: " y

if [ "$x" = "$y" ]; then
    echo "Equal"
else
    echo "Not equal"
fi