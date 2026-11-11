#!/bin/bash
counter=0
x="hi"
#so use (()) or [] for math and [] for string. 
#only [] can have -... like -lt
#use "" for vars in []
# ; means the command ended 
# (which in those 2 cases means the condition ended)
while ((counter < 5)) && [ "$x" != "quit" ]; do

  counter=$((counter + 1)) 

  echo $counter
  if ((counter >= 2)); then
    echo "conuter == $counter"
    x="quit"
  fi

done