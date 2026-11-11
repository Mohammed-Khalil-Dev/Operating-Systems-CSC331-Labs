#!/bin/bash
clear
# "*" read all files
for i in "Good Morning" "Here is the list of Directories and files" * "goodbye"

do

  echo "$i"

done

#in a Array
#{} what inside as a Unit
echo -e "\nIn a Array:"
Array=("Good Morning" "Here is the list of Directories and files"
 * "goodbye")

 for i in "${Array[@]}"
  do
    echo "$i"
  done
