cmake_minimum_required(VERSION 3.5)
project(traffic_model CXX)

include_directories(include)

add_executable(traffic_model
    src/main.cpp 
    src/uniform_model.cpp
    src/poisson_model.cpp
)   