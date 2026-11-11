#!/bin/bash

user=$1

echo "This script will list and count the content of the directory: /home/$user"

echo "Here is the content:"

ls "/home/$user"

count=$(ls "/home/$user" | wc --lines)

echo -e "\nThere are $count items in /home/$user"

