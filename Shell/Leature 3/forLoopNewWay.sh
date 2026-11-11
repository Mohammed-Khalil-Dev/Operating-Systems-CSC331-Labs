#!/bin/bash



sum=0  
#in item1, item2.....
for num in 1 2 3 4 5

do  

  sum=$((sum + num))

done  

echo $sum

#or
sum=0  
Array=(1 2 3 4 5)
for num in "${Array[@]}"

do  

  sum=$((sum + num))

done
echo $sum

#or 
sum=0  
for num in {1..5}
  do
    sum=$((sum + num))
  done
echo $sum 