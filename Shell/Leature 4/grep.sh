#!/bin/bash

echo "Pl. Enter the string to be searched for:"

read x

if [ -z "$x" ]; then

  echo "Error: Invalid String"

  exit 1

fi



echo "Pl. Enter the filename:"

read fname

if [ ! -f "$fname" ]; then

  echo "Error: Invalid Filename"

  exit 1

fi

result=$(grep "$x" "$fname")
if [ -z "$result" ]; then

 echo "Nothing found"
 exit 0
    
fi

echo "$result"