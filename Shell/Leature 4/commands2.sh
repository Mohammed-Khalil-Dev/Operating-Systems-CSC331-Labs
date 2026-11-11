#!/bin/bash

greeting="Welcome"
user=$(whoami) # () commands {} vars?
day=$(date +%A)

echo "${greeting}: ${user}"
echo "date: ${day}"
