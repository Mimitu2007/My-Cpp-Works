cmake_minimum_required(VERSION 3.10)
project(TriangleProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Створення програми та перелік усіх вихідних файлів 
add_executable(TriangleApp main.cpp triangle.cpp triangle.h)