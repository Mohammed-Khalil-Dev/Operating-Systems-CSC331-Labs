#!/bin/bash

echo "1. File name and process ID"
echo "2. Today date"
echo "3. List of text files"
echo "4. Age calculator"
echo "5. Exit"

calcAge(){
    read -p "Enter your birth year: " birthYear
    currentYear=$(date "+%Y")
    Age=$((currentYear - birthYear))
    echo "Your Age is: $Age"
}


while true; 
    do
        read -rp "Enter Your Choice(1 to 5): " input
        case "$input" in
            1) echo "file name: $0, process Id: $$" ;;
            2) echo "today date: $(date)" ;;
            3) echo "sorted files by text: $(ls *.txt | sort)" ;;
            4) calcAge ;;
            5) exit ;;
            *) echo "Invalid Input!"
        esac    
    done


