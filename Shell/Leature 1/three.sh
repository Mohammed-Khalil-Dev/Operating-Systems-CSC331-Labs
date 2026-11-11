#!/bin/bash
echo "read x"
read -r x
echo "$x"
read -rp "read x " x
echo "$x"
echo "I love" "Linux"
name="Linuxs"
echo "I love" $name