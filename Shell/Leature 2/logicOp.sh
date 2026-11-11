#!/bin/bash
echo "Enter number 1 < x < 10:"
read num

if [ "$num" -gt 1 ] && [ "$num" -lt 10 ]; then
      echo "$num * $num = $((num * num))"
else 
    echo "incorrect"
fi

#or we can do this way
if (( num > 1 && num < 10 )); then
    echo "$num * $num = $((num * num))"
else 
    echo "incorrect"
fi
