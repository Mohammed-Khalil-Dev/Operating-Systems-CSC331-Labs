#!/bin/bash

# A Shell Script for Testing Arrays

Fruit[0]="Apple"

Fruit[1]="Banana"

Fruit[2]="Orange"

Fruit[3]="Mango"

Fruit[4]="Cherry"

clear # clear terminal

echo -e "Display all array elements: ${Fruit[*]} \n" # -e understand \n, ...   "*" read array as string

echo -e "Display all array elements: ${Fruit[@]} \n" #"@" read array as array 

echo -e "Display 3rd array element : ${Fruit[2]} \n"

echo -e "Number of elements: ${#Fruit[*]} \n" #  "#" array len

# Loops

Letters=(A B C D)

echo -e "Display all array elements using for-loop: \n"

for i in ${Letters[@]}  #or *

do

  echo $i

done

# add new element

read -p "Please enter a letter: " a

Letters+=($a)

for i in ${Letters[@]}  #better to use functions to avoid repetitions

do

  echo $i

done