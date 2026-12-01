cmake_minimum_required(VERSION 3.28)
project(Heaps C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(errors STATIC errors/errors.c)
target_include_directories(errors PUBLIC errors)

add_executable(skew
        main.c
        skew/skew_heap.c
        skew/skew_heap.h)
target_include_directories(skew PRIVATE skew)
target_link_libraries(skew PRIVATE errors)

add_executable(leftist
        main.c
        leftist/leftist_heap.c
        leftist/leftist_heap.h)
target_include_directories(leftist PRIVATE leftist)
target_link_libraries(leftist PRIVATE errors)

add_executable(treap
        main.c
        treap/treap.c
        treap/treap.h)
target_include_directories(treap PRIVATE treap)
target_link_libraries(treap PRIVATE errors)