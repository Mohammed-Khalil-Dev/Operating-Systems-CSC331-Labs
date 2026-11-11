#!/bin/bash
echo $$ # process Id
echo $1 $2 $3 # first 3 prams. prams are sperated by space
echo $# # entered pram count
echo $* # output all prams as string
echo $? # 0 -> exit without errors
echo $0 # file name
