#!/bin/bash
#Task 1
# mkdir "c backup"
# mkdir "shell backup"

#Task 2
# touch one.c two.c three.sh  four.sh

cFileCount=0
shFileCount=0
for file in *;
    do
        fileExt="${file##*.}"
        if [ "$fileExt" == "c" ]; then
            cFileCount=$((cFileCount + 1))
        elif [ "$fileExt" == "sh" ]; then
            shFileCount=$((shFileCount + 1))
        else
            continue
        fi

     
    done
   
# touch "result.txt"
# echo "$cFileCount" >> "result.txt"
# echo "$shFileCount" >> "result.txt"
#echo "$(whoami)"
#echo "$(whoami)" >> "result.txt"
#cat "result.txt"

# cat "$cFileCount" >> "result.txt"
# cat "$shFileCount" >> "result.txt"
# cat "$(date "+%A")" >> result.txt
echo "$(date "+%A")"
echo "$(date "+%A")" >> "result.txt"
cat "result.txt"