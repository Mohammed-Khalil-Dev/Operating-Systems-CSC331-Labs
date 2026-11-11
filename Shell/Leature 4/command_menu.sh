#!/bin/bash

echo "1. List of files"

echo "2. No. of process"

echo "3. Today's date"

echo "4. Logged User"

echo "5. Current working directory"

echo "6. Exit"


#check command exit code.
while read -p "Please enter your choice: " x;

do

  case $x in

    1) ls ;;

    2) ps ;;

    3) date ;;

    4) whoami ;;

    5) pwd ;;

    6) exit ;;

    *) echo "Invalid choice!!" ;;

  esac

  echo "**********************"

done