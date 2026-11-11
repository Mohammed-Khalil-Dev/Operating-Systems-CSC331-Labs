#!/bin/bash
clear

read -p "Enter the value of a: " a

read -p "Enter the value of b: " b



addition()

{

  add=$(($a + $b))

  echo "Addition of two numbers is: $add"

}



subtract()

{

  sub=$(($a - $b))

  echo "Subtraction of two numbers is: $sub"

}



echo "***********"

echo "FIRST FUNCTION CALLING"

addition

echo "***********"

echo "SECOND FUNCTION CALLING"

subtract

echo "***********"