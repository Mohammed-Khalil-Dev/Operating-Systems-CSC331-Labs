#!/bin/bash

# A Shell Script for Testing Arrays
#if value exists override. 
#if dont add the element on the postion.
#All elemets that are not set are ignored in loops 
#Arrays in bash like dict or hashmaps but for numbers
Fruit[0]="Apple"

Fruit[1]="Banana"

Fruit[2]="Orange"

Fruit[3]="Mango"
# skip 4 to 6
Fruit[7]="Cherry"

clear # clear terminal

echo -e "Display all array elements: ${Fruit[*]} \n" # -e understand \n, ...   "*" read array as string

echo -e "Display all array elements: ${Fruit[@]} \n" #"@" read array as array 

echo -e "Display 3rd array element : ${Fruit[2]} \n"

echo -e "Number of elements: ${#Fruit[*]} \n" #  "#" array len/ count

# Loops

Letters=("A" "B" "C" "D")

echo -e "Display all array elements using for-loop: \n"
# * and @ only matter with " " where * as single str and @ as elements
for i in "${Letters[@]}"  

do

  echo $i

done

# add new element

read -p "Please enter a letter: " a
# "" to treat input as a single element and dont split if there are a space
# () array syntax to append a new element to the existing array
Letters+=("$a")

# "" so not to split elements 
for i in "${Letters[@]}"  #better to use functions to avoid repetitions

do

  echo $i

done