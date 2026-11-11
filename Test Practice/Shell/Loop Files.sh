#!/bin/bash

fileCount=0
handleDirFiles(){
    local file # so other calls dont override.
    for file in "$@"; #all prams as array (elements)
    do
        #check if file exist
        if [ ! -e "$file" ]; then
            continue
        fi    

        if [ -d "$file" ]; then # if dict
            fileCount=$((fileCount + 1))
            echo "${fileCount}. folder name: $file"
            handleDirFiles "${file}"/* # pass all files in this folder
        elif [ -f "$file" ]; then # if reglur file
            fileCount=$((fileCount + 1))
            handleRegularFiles "$file"
        else 
            echo "something wrong"
        fi    
    done
}
handleRegularFiles(){
    echo "${fileCount}. file name: $1"
}
#sent multiple prams
handleDirFiles * # all files where the treminal pwd at.

echo "file count: $fileCount"

