cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(The_Polynomial_Calculator)

include(cmake/function.cmake)

add_subdirectory(main)
add_subdirectory(lib_dijkstra)
add_subdirectory(lib_graph)
add_subdirectory(lib_heap)
add_subdirectory(lib_interface)

option(BTEST "build test?" ON)

if(BTEST)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory("third_party/gtest" EXCLUDE_FROM_ALL)
    enable_testing()
    add_subdirectory(tests)
endif()


