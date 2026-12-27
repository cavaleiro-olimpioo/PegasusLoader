#!/bin/bash

rm -rf ./compile/programInterface

g++ -std=c++20 -O2 -Wall -Wextra -o compile/programInterface \
    interface/src/main.cpp \
    -lcurl

./compile/programInterface