#!/bin/bash
a="Linux"

b="Windows"

# Equal

if [ "$a" == "$b" ]; then

  echo "$a = $b : strings are equal"

else

  echo "$a = $b : strings are not equal"

fi



# Not equal

if [ "$a" != "$b" ]; then

  echo "$a != $b : strings are not equal"

else

  echo "$a != $b : strings are equal"

fi



# String length zero

if [ -z "$a" ]; then

  echo "-z $a : string length is zero"

else

  echo "-z $a : string length is not zero"

fi



# String length non-zero

if [ -n "$a" ]; then

  echo "-n $a : string length is not zero"

else

  echo "-n $a : string length is zero"

fi



# String not empty (implicit test)

if [ "$a" ]; then

  echo "$a : string is not empty"

else

  echo "$a : string is empty"

fi