#!/bin/bash
# Display the extension of the files

filename="my.file.sh.exe"
 # "#" number of . in split to display?
 # "*" dont include what before split var?
echo "The Extension of the file is ${filename##*x}" # "#" number of after . to display?

echo "************"

file_ext=${filename##*.}

echo "$file_ext"