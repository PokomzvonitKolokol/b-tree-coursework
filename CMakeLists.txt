cmake_minimum_required(VERSION 3.10)
project(BTreeCoursework VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(btree_tests main.cpp)

if(MSVC)
    target_compile_options(btree_tests PRIVATE /W4)
else()
    target_compile_options(btree_tests PRIVATE -Wall -Wextra)
endif()