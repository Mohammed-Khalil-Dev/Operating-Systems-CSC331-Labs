#!/bin/bash
echo "Welcome to the Language Translator"

echo "***********************************"

echo "Select the Language"

echo "1-English 2-American 3-Urdu 4-Arabic 5-Australian"

echo "6-French  7-German  8-Spanish 9-Japanese 10-Chinese"

echo "Type 0 to exit."

while true
do

  read -p "Enter your choice: " f



  case $f in

    1) echo "hello in English" ;;

    2) echo "howdy in American" ;;

    3) echo "Salam in Urdu" ;;

    4) echo "Marhaba in Arabic" ;;

    5) echo "g'day in Australian" ;;

    6) echo "bonjour in French" ;;

    7) echo "Hallo in German" ;;

    8) echo "Hola in Spanish" ;;

    9) echo "Konnichiwa in Japanese" ;;

    10) echo "Nihao in Chinese" ;; # ;; mean case break

    0) echo "Exiting..."; break ;;  # "break" for while

    *) echo "Wrong input" ;;

  esac # oppsite order of case



  echo "***********************************"

done