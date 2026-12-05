#!/bin/bash

rm -rf ./compile/program

g++ -std=c++20 -O2 -Wall -Wextra -o compile/program \
    proxy/src/main.cpp \
    proxy/src/util/SocketAuxiliar.cpp \
    proxy/src/util/Keypressed.hpp \
    proxy/src/net/SocketsComunication.cpp \
    proxy/src/net/sockets/MainSocket.cpp \
    proxy/src/net/sockets/ClientSocket.cpp \
    proxy/src/net/sockets/BackendSocket.cpp \
    proxy/src/balancer/types/RoundRobin.cpp \
    -lcurl