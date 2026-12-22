cmake_minimum_required(VERSION 3.28)
project(grafcet)

set(GRAFCET_MAX_NODE_PARENTS 10 CACHE STRING "Max parents per node")
set(GRAFCET_MAX_NODE_CHILDREN 10 CACHE STRING "Max children per node")
set(GRAFCET_MAX_QUEUE_SIZE 10 CACHE STRING "Max queue size")
add_library(grafcet STATIC src/StateMachine.cpp src/Static.cpp)
target_include_directories(grafcet PUBLIC include)
target_compile_options(grafcet PRIVATE --std=c++20 -Wall -Wextra -Wpedantic -fexceptions)

if(GRAFCET_TEST)
    add_executable(grafcet_test test/test.cpp
        src/StateMachine.cpp
        src/Static.cpp
    )
    target_include_directories(grafcet_test PUBLIC include)
endif()

target_include_directories(grafcet PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_BINARY_DIR}/generated
)
