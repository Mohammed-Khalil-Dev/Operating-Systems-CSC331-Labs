#!/bin/bash
echo "process Id: $$" # process Id
echo "First 3 prams: $1 $2 $3" # first 3 prams. prams are sperated by space
echo "Pram count: $#" # entered pram count
echo "All prams: $*" # output all prams as string
echo "exit without error? $?" # 0 -> exit without errors
echo "file name: $0" # file name
