#!/bin/sh

# auto_rm_tmp.sh - automatically remove .tmp files from a folder at intervals



# Ask user for folder path

echo "Enter the folder path to clean .tmp files from:"

read folder



# Ask user for interval in seconds

echo "Enter the interval in seconds:"

read interval



# Check if folder exists

if [ ! -d "$folder" ]; then

  echo "Folder does not exist!"

  exit 1

fi



echo "Starting automatic cleanup of .tmp files from $folder every $interval seconds..."

echo "Press Ctrl-C to stop."



# Infinite loop

while true; do

  # Remove all .tmp files

  rm -v "$folder"/*.tmp 2>/dev/null

  # Wait for the interval

  sleep "$interval"

done