cmake_minimum_required(VERSION 3.10)

# Project Name
project(SmartTranslate) 

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

add_executable(SmartTranslate ${SOURCES})