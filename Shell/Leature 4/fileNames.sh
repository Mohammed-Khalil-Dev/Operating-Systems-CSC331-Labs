#!/bin/bash

for filename in $(ls 'Shell/Leature 3' --all) # better to use *

do
  # use ## to remove the longest match of *. in filename. so what left is last extension
  # for example "archive.tar.gz" longest match is "archive.tar." so it removes and left is "gz"
  ext="${filename##*.}" 
    
  case "$ext" in

    c)  echo "$filename : C source file" ;;

    o)  echo "$filename : Object file" ;;

    sh) echo "$filename : Shell script" ;;

    txt) echo "$filename : Text file" ;;

    *)  echo "$filename : Not processed" ;;

  esac

done