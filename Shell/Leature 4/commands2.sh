#!/bin/bash

greeting="Welcome"
#$() get command output.
#$(()) get math output.
#${} get var 
user=$(whoami) 
day=$(date +%A)
day2=$day
echo "${greeting}: ${user}"
echo "date: ${day2}"
