#!/bin/bash
clear

read -p "Enter the value of a: " a

read -p "Enter the value of b: " b



addition()
{

  add=$((a + b))

  echo "Addition of two numbers is: $add"

}


#prams not in () instead it passwed as args and gotten with $1.. . for example subtract 1 2
#you can only return exit code from 0 to 255
subtract()
{

  sub=$((a - b))

  echo "Subtraction of two numbers is: $sub"

}



echo "***********"

echo "FIRST FUNCTION CALLING"

addition

echo "***********"

echo "SECOND FUNCTION CALLING"

subtract

echo "***********"