cmake_minimum_required(VERSION 3.10)

# Project Name
project(SmartTranslate) 

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_PREFIX_PATH "D:/Qt/6.9.1/msvc2022_64")

find_package(Qt6 REQUIRED COMPONENTS Core)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

add_executable(SmartTranslate ${SOURCES})

target_link_libraries(SmartTranslate Qt6::Core)

add_custom_command(TARGET SmartTranslate POST_BUILD
    COMMAND D:/Qt/6.9.1/msvc2022_64/bin/windeployqt.exe
    $<TARGET_FILE:SmartTranslate>
)