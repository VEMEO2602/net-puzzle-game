cmake_minimum_required(VERSION 2.8)
project(game_text C)
include(CTest)

enable_testing()
link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)

target_link_libraries(game_text game)