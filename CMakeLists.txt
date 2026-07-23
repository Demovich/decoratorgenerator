cmake_minimum_required(VERSION 3.20)
project(auto_decorator)

find_package(Geode REQUIRED)

add_library(${PROJECT_NAME} MODULE
    src/main.cpp
)

setup_geode_mod(${PROJECT_NAME})
