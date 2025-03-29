cmake_minimum_required(VERSION 3.10)
project(game_text C)

include(CTest)
enable_testing()

include(sdl2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

include_directories(${SDL2_ALL_INC})

link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall --coverage")

add_executable(game_text game_text.c)
add_executable(game_solve game_solve.c)


add_executable(game_test_qdao001 game_test_qdao001.c)
add_executable(game_test_tnguyen060 game_test_tnguyen060.c)
add_executable(game_test_spham game_test_spham.c)
add_executable(game_random game_random.c)
add_executable(game_sdl game_sdl.c model.c)

add_library(game game.c game_tools.c game_aux.c game_ext.c game_private.c queue.c)

target_link_libraries(game_text ${SDL2_ALL_LIBS} game) 
target_link_libraries(game_solve ${SDL2_ALL_LIBS} game)
target_link_libraries(game_sdl ${SDL2_ALL_LIBS} game m)


target_link_libraries(game_test_tnguyen060 game)
target_link_libraries(game_test_qdao001 game)
target_link_libraries(game_test_spham game)
target_link_libraries(game_random ${SDL2_ALL_LIBS} game)


add_test(test_qdao001_dummy ./game_test_qdao001 dummy)
add_test(test_spham_dummy ./game_test_spham dummy)
add_test(test_tnguyen060_dummy ./game_test_tnguyen060 dummy)

add_test(test_tnguyen060_test_game_get_piece_shape ./game_test_tnguyen060 game_get_piece_shape)
add_test(test_tnguyen060_test_game_get_piece_orientation ./game_test_tnguyen060 game_get_piece_orientation)
add_test(test_tnguyen060_test_game_play_move ./game_test_tnguyen060 game_play_move)
add_test(test_tnguyen060_test_game_won ./game_test_tnguyen060 game_won)
add_test(test_tnguyen060_test_game_reset_orientation ./game_test_tnguyen060 game_reset_orientation)
add_test(test_tnguyen060_test_game_shuffle_orientation ./game_test_tnguyen060 game_shuffle_orientation)
add_test(test_tnguyen060_test_game_print ./game_test_tnguyen060 game_print)



add_test(test_spham_test_game_new_empty ./game_test_spham game_new_empty)
add_test(test_spham_test_game_new ./game_test_spham game_new)
add_test(test_spham_test_game_copy ./game_test_spham game_copy)
add_test(test_spham_test_game_equal ./game_test_spham game_equal)
add_test(test_spham_test_game_delete ./game_test_spham game_delete)
add_test(test_spham_test_game_set_piece_shape ./game_test_spham game_set_piece_shape)
add_test(test_spham_test_game_set_piece_orientation ./game_test_spham game_set_piece_orientation)
add_test(test_spham_test_game_load ./game_test_spham game_load)
add_test(test_spham_test_game_save ./game_test_spham game_save)


add_test(test_qdao001_test_game_default ./game_test_qdao001 game_default)
add_test(test_qdao001_test_game_default_solution ./game_test_qdao001 game_default_solution)
add_test(test_qdao001_test_game_get_ajacent_square ./game_test_qdao001 game_get_ajacent_square)
add_test(test_qdao001_test_game_has_half_edge ./game_test_qdao001 game_has_half_edge)
add_test(test_qdao001_test_game_check_edge ./game_test_qdao001 game_check_edge)
add_test(test_qdao001_test_game_is_well_paired ./game_test_qdao001 game_is_well_paired)
add_test(test_qdao001_test_game_is_connected ./game_test_qdao001 game_is_connected)
add_test(test_qdao001_test_game_solve ./game_test_qdao001 game_solve)
add_test(test_qdao001_test_game_nb_solutions ./game_test_qdao001 game_nb_solutions)


add_test(test_tnguyen060_test_game_new_ext ./game_test_tnguyen060 game_new_ext)
add_test(test_tnguyen060_test_game_new_empty_ext ./game_test_tnguyen060 game_new_empty_ext)
add_test(test_tnguyen060_test_game_nb_rows ./game_test_tnguyen060 game_nb_rows)
add_test(test_tnguyen060_test_game_nb_cols ./game_test_tnguyen060 game_nb_cols)
add_test(test_tnguyen060_test_game_is_wrapping ./game_test_tnguyen060 game_is_wrapping)
add_test(test_tnguyen060_test_game_undo ./game_test_tnguyen060 game_undo)
add_test(test_tnguyen060_test_game_redo ./game_test_tnguyen060 game_redo)

file(COPY misc DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

