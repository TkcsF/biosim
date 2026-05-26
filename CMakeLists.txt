cmake_minimum_required(VERSION 3.20)
project(BioSim)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
include_directories(assets)

file(GLOB SOURCES
    src/*.cpp
)

add_executable(EvoSim ${SOURCES})
