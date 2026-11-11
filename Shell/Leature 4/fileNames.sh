#!/bin/bash

for filename in $(ls --all) # better to use *

do

  ext="${filename##*.}" # Take extension available in a filename
    
  case "$ext" in

    c)  echo "$filename : C source file" ;;

    o)  echo "$filename : Object file" ;;

    sh) echo "$filename : Shell script" ;;

    txt) echo "$filename : Text file" ;;

    *)  echo "$filename : Not processed" ;;

  esac

done