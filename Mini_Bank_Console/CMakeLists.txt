cmake_minimum_required(VERSION 4.0)
project(MiniBank)

set(CMAKE_CXX_STANDARD 20)

add_executable(MiniBank main.cpp
        Account.cpp
        Account.h
        Bank.cpp
        Bank.h
)
