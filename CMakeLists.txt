cmake_minimum_required(VERSION 3.5)
project(game_text C)

include(CTest)
enable_testing()

link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)
add_executable(game_test_qdao001 game_test_qdao001.c)
add_executable(game_test_tnguyen060 game_test_tnguyen060.c)
add_executable(game_test_spham game_test_spham.c)


target_link_libraries(game_text game)
target_link_libraries(game_test_tnguyen060 game)
target_link_libraries(game_test_qdao001 game)
target_link_libraries(game_test_spham game)


add_test(test_qdao001_dummy ./game_test_qdao001 dummy)
add_test(test_spham_dummy ./game_test_spham dummy)
add_test(test_tnguyen060_dummy ./game_test_tnguyen060 dummy)



