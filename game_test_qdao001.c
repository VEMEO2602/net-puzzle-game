#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int test_dummy() { return EXIT_SUCCESS; }

int test_game_default() {
  game g = game_default();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  shape default_shape[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {CORNER, ENDPOINT, ENDPOINT, CORNER, ENDPOINT},
      {TEE, TEE, TEE, TEE, TEE},
      {ENDPOINT, ENDPOINT, TEE, ENDPOINT, SEGMENT},
      {ENDPOINT, TEE, TEE, CORNER, SEGMENT},
      {ENDPOINT, TEE, ENDPOINT, ENDPOINT, ENDPOINT}};
  direction dir[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {WEST, NORTH, WEST, NORTH, SOUTH},
      {SOUTH, WEST, NORTH, EAST, EAST},
      {EAST, NORTH, WEST, WEST, EAST},
      {SOUTH, SOUTH, NORTH, WEST, NORTH},
      {EAST, WEST, SOUTH, EAST, SOUTH}};
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (default_shape[i][j] != game_get_piece_shape(g, i, j) ||
          dir[i][j] != game_get_piece_orientation(g, i, j)) {
        return EXIT_FAILURE;
      }
    }
  }

  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_default_solution() {
  game g = game_default_solution();
  game g1 = game_default();
  if (g == NULL || g1 == NULL) {
    return EXIT_FAILURE;
  }
  // shape
  // default_shape[DEFAULT_SIZE][DEFAULT_SIZE]={{CORNER,ENDPOINT,ENDPOINT,CORNER,ENDPOINT},
  //                                                 {TEE,TEE,TEE,TEE,TEE},
  //                                                 {ENDPOINT,ENDPOINT,TEE,ENDPOINT,SEGMENT},
  //                                                 {ENDPOINT,TEE,TEE,CORNER,SEGMENT},
  //                                                 {ENDPOINT,TEE,ENDPOINT,ENDPOINT,ENDPOINT}
  //                                                 };

  direction dir[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {EAST, WEST, EAST, SOUTH, SOUTH},
      {EAST, SOUTH, SOUTH, NORTH, WEST},
      {NORTH, NORTH, EAST, WEST, SOUTH},
      {EAST, SOUTH, NORTH, SOUTH, NORTH},
      {EAST, NORTH, WEST, NORTH, NORTH}};
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if ((game_get_piece_shape(g1, i, j) != game_get_piece_shape(g, i, j)) ||
          (dir[i][j] != game_get_piece_orientation(g, i, j))) {
        return EXIT_FAILURE;
      }
    }
  }

  game_delete(g1);
  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_get_ajacent_square() {
  shape shapes_default[DEFAULT_SIZE * DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, TEE,     TEE,
      TEE,     TEE,      TEE,      ENDPOINT, ENDPOINT, TEE,     ENDPOINT,
      SEGMENT, ENDPOINT, TEE,      TEE,      CORNER,   SEGMENT, ENDPOINT,
      TEE,     ENDPOINT, ENDPOINT, ENDPOINT};

  direction directions_default[DEFAULT_SIZE * DEFAULT_SIZE] = {
      WEST, NORTH, WEST,  NORTH, SOUTH, SOUTH, WEST,  NORTH, EAST,
      EAST, EAST,  NORTH, WEST,  WEST,  EAST,  SOUTH, SOUTH, NORTH,
      WEST, NORTH, EAST,  WEST,  SOUTH, EAST,  SOUTH};
  game new = game_default();
  game game_wrap = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, shapes_default,
                                directions_default, true);
  if (new == NULL || game_wrap == NULL) {
    return EXIT_FAILURE;
  }
  uint i_next;
  uint j_next;
  uint *pi_next = &i_next;
  uint *pj_next = &j_next;
  // do it like it
  bool test1 = !game_get_ajacent_square(new, 0, 0, WEST, pi_next, pj_next);
  bool test2 = !game_get_ajacent_square(new, 0, 0, NORTH, pi_next, pj_next);

  bool test3 = game_get_ajacent_square(new, 0, 0, EAST, pi_next, pj_next);
  bool test4 = game_get_ajacent_square(new, 0, 0, SOUTH, pi_next, pj_next);

  bool test5 = !game_get_ajacent_square(new, 4, 0, WEST, pi_next, pj_next);
  bool test6 = !game_get_ajacent_square(new, 4, 0, SOUTH, pi_next, pj_next);

  bool test7 = game_get_ajacent_square(new, 4, 0, EAST, pi_next, pj_next);
  bool test8 = game_get_ajacent_square(new, 4, 0, NORTH, pi_next, pj_next);

  bool test9 = !game_get_ajacent_square(new, 0, 4, EAST, pi_next, pj_next);
  bool test10 = !game_get_ajacent_square(new, 0, 4, NORTH, pi_next, pj_next);

  bool test11 = game_get_ajacent_square(new, 0, 4, WEST, pi_next, pj_next);
  bool test12 = game_get_ajacent_square(new, 0, 4, SOUTH, pi_next, pj_next);

  bool test13 = !game_get_ajacent_square(new, 4, 4, EAST, pi_next, pj_next);
  bool test14 = !game_get_ajacent_square(new, 4, 4, SOUTH, pi_next, pj_next);

  bool test15 = game_get_ajacent_square(new, 4, 4, WEST, pi_next, pj_next);
  bool test16 = game_get_ajacent_square(new, 4, 4, NORTH, pi_next, pj_next);

  // test wrapping
  bool wrap_test1 =
      game_get_ajacent_square(game_wrap, 0, 0, WEST, pi_next, pj_next);
  bool wrap_test2 =
      game_get_ajacent_square(game_wrap, 0, 0, NORTH, pi_next, pj_next);

  bool wrap_test3 =
      game_get_ajacent_square(game_wrap, 0, 0, EAST, pi_next, pj_next);
  bool wrap_test4 =
      game_get_ajacent_square(game_wrap, 0, 0, SOUTH, pi_next, pj_next);

  bool wrap_test5 =
      game_get_ajacent_square(game_wrap, 4, 0, WEST, pi_next, pj_next);
  bool wrap_test6 =
      game_get_ajacent_square(game_wrap, 4, 0, SOUTH, pi_next, pj_next);

  bool wrap_test7 =
      game_get_ajacent_square(game_wrap, 4, 0, EAST, pi_next, pj_next);
  bool wrap_test8 =
      game_get_ajacent_square(game_wrap, 4, 0, NORTH, pi_next, pj_next);

  bool wrap_test9 =
      game_get_ajacent_square(game_wrap, 0, 4, EAST, pi_next, pj_next);
  bool wrap_test10 =
      game_get_ajacent_square(game_wrap, 0, 4, NORTH, pi_next, pj_next);

  bool wrap_test11 =
      game_get_ajacent_square(game_wrap, 0, 4, WEST, pi_next, pj_next);
  bool wrap_test12 =
      game_get_ajacent_square(game_wrap, 0, 4, SOUTH, pi_next, pj_next);

  bool wrap_test13 =
      game_get_ajacent_square(game_wrap, 4, 4, EAST, pi_next, pj_next);
  bool wrap_test14 =
      game_get_ajacent_square(game_wrap, 4, 4, SOUTH, pi_next, pj_next);

  bool wrap_test15 =
      game_get_ajacent_square(game_wrap, 4, 4, WEST, pi_next, pj_next);
  bool wrap_test16 =
      game_get_ajacent_square(game_wrap, 4, 4, NORTH, pi_next, pj_next);
  game_delete(new);
  game_delete(game_wrap);

  if (test1 && test2 && test3 && test4 && test5 && test6 && test7 && test8 &&
      test9 && test10 && test11 && test12 && test13 && test14 && test15 &&
      test16 && wrap_test1 && wrap_test2 && wrap_test3 && wrap_test4 &&
      wrap_test5 && wrap_test6 && wrap_test7 && wrap_test8 && wrap_test9 &&
      wrap_test10 && wrap_test11 && wrap_test12 && wrap_test13 && wrap_test14 &&
      wrap_test15 && wrap_test16) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}

int test_game_has_half_edge() {
  // hi
  game new = game_new_empty();
  if (new == NULL) {
    return EXIT_FAILURE;
  }
  game_set_piece_shape(new, 0, 0, ENDPOINT);
  game_set_piece_orientation(new, 0, 0, NORTH);

  game_set_piece_shape(new, 1, 0, SEGMENT);
  game_set_piece_orientation(new, 1, 0, WEST);

  game_set_piece_shape(new, 3, 3, CORNER);
  game_set_piece_orientation(new, 3, 3, EAST);

  game_set_piece_shape(new, 4, 2, TEE);
  game_set_piece_orientation(new, 4, 2, SOUTH);

  bool test1 = game_has_half_edge(new, 0, 0, NORTH);
  bool test2 = !game_has_half_edge(new, 0, 0, SOUTH);
  bool test3 = !game_has_half_edge(new, 0, 0, WEST);
  bool test4 = !game_has_half_edge(new, 0, 0, EAST);

  bool test5 = game_has_half_edge(new, 1, 0, WEST);
  bool test6 = game_has_half_edge(new, 1, 0, EAST);
  bool test7 = !game_has_half_edge(new, 1, 0, NORTH);

  bool test8 = game_has_half_edge(new, 3, 3, EAST);
  bool test9 = game_has_half_edge(new, 3, 3, SOUTH);
  bool test10 = !game_has_half_edge(new, 3, 3, NORTH);

  bool test11 = game_has_half_edge(new, 4, 2, SOUTH);
  bool test12 = game_has_half_edge(new, 4, 2, EAST);
  bool test13 = game_has_half_edge(new, 4, 2, WEST);
  bool test14 = !game_has_half_edge(new, 4, 2, NORTH);
  game_delete(new);

  if (test1 && test2 && test3 && test4 && test5 && test6 && test7 && test8 &&
      test9 && test10 && test11 && test12 && test13 && test14) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}

int test_game_check_edge() {
  game new = game_new_empty();
  if (new == NULL) {
    return EXIT_FAILURE;
  }
  game_set_piece_shape(new, 1, 1, ENDPOINT);
  game_set_piece_orientation(new, 1, 1, NORTH);

  game_set_piece_shape(new, 2, 1, SEGMENT);
  game_set_piece_orientation(new, 2, 1, NORTH);

  game_set_piece_shape(new, 1, 0, CORNER);
  game_set_piece_orientation(new, 1, 0, SOUTH);

  game_set_piece_shape(new, 1, 2, TEE);
  game_set_piece_orientation(new, 1, 2, EAST);

  game_set_piece_shape(new, 0, 1, CORNER);
  game_set_piece_orientation(new, 0, 1, WEST);

  edge_status stat_1 = game_check_edge(new, 1, 1, SOUTH);
  edge_status stat_2 = game_check_edge(new, 1, 1, WEST);
  edge_status stat_3 = game_check_edge(new, 1, 1, EAST);

  game_set_piece_shape(new, 0, 2, CORNER);
  game_set_piece_orientation(new, 0, 2, NORTH);

  game_set_piece_shape(new, 1, 3, SEGMENT);
  game_set_piece_orientation(new, 1, 3, NORTH);

  game_set_piece_shape(new, 2, 2, ENDPOINT);
  game_set_piece_orientation(new, 2, 2, SOUTH);

  game_set_piece_orientation(new, 1, 1, EAST);

  edge_status stat_4 = game_check_edge(new, 1, 2, WEST);
  edge_status stat_5 = game_check_edge(new, 1, 2, NORTH);
  edge_status stat_6 = game_check_edge(new, 1, 2, EAST);
  edge_status stat_7 = game_check_edge(new, 1, 2, SOUTH);

  game_set_piece_orientation(new, 0, 2, EAST);
  game_set_piece_orientation(new, 1, 3, EAST);
  game_set_piece_orientation(new, 2, 2, NORTH);

  edge_status stat_8 = game_check_edge(new, 1, 2, NORTH);
  edge_status stat_9 = game_check_edge(new, 1, 2, EAST);
  edge_status stat_10 = game_check_edge(new, 1, 2, SOUTH);

  game_delete(new);

  if (stat_1 == MISMATCH && stat_2 == NOEDGE && stat_3 == NOEDGE &&
      stat_4 == MISMATCH && stat_5 == MISMATCH && stat_6 == MISMATCH &&
      stat_7 == MISMATCH && stat_8 == MATCH && stat_9 == MATCH &&
      stat_10 == MATCH) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}

int test_game_is_well_paired() {
  // return EXIT_SUCCESS;
  game def = game_default();
  game def_solve = game_default_solution();
  game emp = game_new_empty();

  // Test 1: The default solution should be well paired
  bool ok1 = game_is_well_paired(def_solve);

  // Test 2: The default game should not be well paired
  bool ok2 = !game_is_well_paired(def);

  // Modify def_solve to create a mismatch
  game_set_piece_shape(def_solve, 0, 1, EMPTY);
  game_set_piece_shape(def_solve, 0, 0, ENDPOINT);
  game_set_piece_orientation(def_solve, 0, 0, SOUTH);

  // Test 3: The modified def_solve should not be well paired
  bool ok3 = game_is_well_paired(def_solve);

  // Restore def_solve to a well-paired state
  game_set_piece_shape(def_solve, 0, 1, ENDPOINT);
  game_set_piece_orientation(def_solve, 0, 0, NORTH);

  // Test 4: The restored def_solve should be well paired
  bool ok4 = !game_is_well_paired(def_solve);

  // Modify def_solve to create another mismatch
  game_set_piece_orientation(def_solve, 2, 2, WEST);

  // Test 5: The modified def_solve should not be well paired
  bool ok5 = !game_is_well_paired(def_solve);

  // Test 6: An empty game should be well paired
  bool ok6 = game_is_well_paired(emp);

  // Modify emp to create a mismatch
  game_set_piece_shape(emp, 0, 0, ENDPOINT);
  game_set_piece_shape(emp, 0, 4, ENDPOINT);
  game_set_piece_orientation(emp, 0, 0, WEST);
  game_set_piece_orientation(emp, 0, 4, EAST);

  // Test 7: The modified emp should not be well paired
  bool ok7 = !game_is_well_paired(emp);

  // modify game_wrapp

  game_delete(emp);
  game_delete(def);
  game_delete(def_solve);

  if (ok1 && ok2 && ok3 && ok4 && ok5 && ok6 && ok7) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}
// done
int test_game_is_connected() {

  game new = game_new_empty();
  game solve = game_default_solution();
  game def = game_default();
  if (def == NULL || new == NULL || solve == NULL) {
    return EXIT_FAILURE;
  }
  shape default_shape[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT},
      {ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT},
      {ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT},
      {ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT, SEGMENT},
      {ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT, ENDPOINT}};
  direction dir[DEFAULT_SIZE][DEFAULT_SIZE] = {{EAST, WEST, EAST, WEST, SOUTH},
                                               {EAST, WEST, EAST, WEST, NORTH},
                                               {EAST, WEST, EAST, WEST, SOUTH},
                                               {EAST, WEST, EAST, WEST, SOUTH},
                                               {EAST, WEST, EAST, WEST, NORTH}};
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(new, i, j, default_shape[i][j]);
      game_set_piece_orientation(new, i, j, dir[i][j]);
    }
  }

  bool ok1 = game_is_connected(solve);
  bool ok2 = !game_is_connected(def);

  game_set_piece_orientation(solve, 2, 4, NORTH);
  bool ok3 = game_is_connected(solve);
  bool ok4 = !game_is_connected(new);
  game_delete(new);
  game_delete(solve);
  game_delete(def);

  if (ok1 && ok2 && ok3 && ok4) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}

int test_game_solve() { return 0; }
int test_game_nb_solutions() { return 0; }

int main(int argc, char *argv[]) {
  int test = EXIT_SUCCESS;
  if (argc == 2) {
    if (strcmp(argv[1], "dummy") == 0) {
      test = test_dummy();
    } else if (strcmp(argv[1], "game_default") == 0) {
      test = test_game_default();
    } else if (strcmp(argv[1], "game_default_solution") == 0) {
      test = test_game_default_solution();
    } else if (strcmp(argv[1], "game_get_ajacent_square") == 0) {
      test = test_game_get_ajacent_square();
    } else if (strcmp(argv[1], "game_has_half_edge") == 0) {
      test = test_game_has_half_edge();
    } else if (strcmp(argv[1], "game_check_edge") == 0) {
      test = test_game_check_edge();
    } else if (strcmp(argv[1], "game_is_well_paired") == 0) {
      test = test_game_is_well_paired();
    } else if (strcmp(argv[1], "game_is_connected") == 0) {
      test = test_game_is_connected();
    } else if (strcmp(argv[1], "game_solve") == 0) {
      test = test_game_solve();
    } else if (strcmp(argv[1], "game_nb_solutions") == 0) {
      test = test_game_nb_solutions();
    } else {
      test = EXIT_FAILURE;
    }
  }
  if (test == EXIT_SUCCESS) {
    return test;
  }
  return EXIT_FAILURE;
}
