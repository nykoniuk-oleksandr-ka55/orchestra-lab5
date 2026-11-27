cmake_minimum_required(VERSION 3.20)
project(orchestra_lab5)

set(CMAKE_CXX_STANDARD 14)

# Лабораторна робота 5: патерни "Фабричний метод" і "Стратегія"
file(GLOB SOURCES src/*.cpp src/*.h)
add_executable(orchestra_lab5 ${SOURCES})
target_include_directories(orchestra_lab5 PRIVATE src)
