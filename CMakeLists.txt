cmake_minimum_required(VERSION 4.1)
project(mini_datenbank)

set(CMAKE_CXX_STANDARD 20)

add_executable(mini_datenbank main.cpp
        Database.cpp
        Database.h
        Person.cpp
        Person.h)
