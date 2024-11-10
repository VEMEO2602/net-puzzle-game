#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

int test_dummy() { return EXIT_SUCCESS; }

// check so negative
int test_game_play_move() {
  game g = game_default();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, 1);
  direction dir1 = game_get_piece_orientation(g, 0, 0);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, 2);
  direction dir2 = game_get_piece_orientation(g, 0, 0);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, 3);
  direction dir3 = game_get_piece_orientation(g, 0, 0);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, 4);
  direction dir4 = game_get_piece_orientation(g, 0, 0);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, -1);
  direction dir5 = game_get_piece_orientation(g, 0, 0);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, -2);
  direction dir6 = game_get_piece_orientation(g, 0, 0);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, -3);
  direction dir7 = game_get_piece_orientation(g, 0, 0);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_play_move(g, 0, 0, -4);
  direction dir8 = game_get_piece_orientation(g, 0, 0);
  if (dir1 == EAST && dir2 == SOUTH && dir3 == WEST && dir4 == NORTH &&
      dir5 == WEST && dir6 == SOUTH && dir7 == EAST && dir8 == NORTH) {
    game_delete(g);
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}

int test_game_get_piece_shape() {
  game g = game_default();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  game_set_piece_shape(g, 0, 0, ENDPOINT);
  game_set_piece_shape(g, 0, 1, SEGMENT);
  game_set_piece_shape(g, 1, 0, TEE);

  shape endpoint = game_get_piece_shape(g, 0, 0);
  shape segment = game_get_piece_shape(g, 0, 1);
  shape tee = game_get_piece_shape(g, 1, 0);

  if (endpoint == ENDPOINT && segment == SEGMENT && tee == TEE) {
    game_delete(g);
    return EXIT_SUCCESS;
  }
  game_delete(g);
  return EXIT_FAILURE;
}

int test_game_get_piece_orientation() {
  game g = game_default();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_set_piece_orientation(g, 0, 1, EAST);
  game_set_piece_orientation(g, 1, 0, SOUTH);

  direction north = game_get_piece_orientation(g, 0, 0);
  direction east = game_get_piece_orientation(g, 0, 1);
  direction south = game_get_piece_orientation(g, 1, 0);

  if (north == NORTH && east == EAST && south == SOUTH) {
    game_delete(g);
    return EXIT_SUCCESS;
  }
  game_delete(g);
  return EXIT_FAILURE;
}

int test_game_reset_orientation() {
  game g = game_default();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  game_reset_orientation(g);
  direction ori;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      ori = game_get_piece_orientation(g, i, j);
      if (ori != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }
  game_delete(g);
  return EXIT_SUCCESS;
}
int check_pieces(game g1, game g2) {
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      direction dir1 = game_get_piece_orientation(g1, i, j);
      direction dir2 = game_get_piece_orientation(g2, i, j);
      if (dir1 != dir2) {
        return EXIT_SUCCESS;
      }
    }
  }
  return EXIT_FAILURE;
}
int test_game_shuffle_orientation() {
  game g1 = game_default();
  game g2 = game_copy(g1);
  if (g1 == NULL || g2 == NULL) {
    return EXIT_FAILURE;
  }
  game_shuffle_orientation(g2);
  int test1 = !check_pieces(g1, g2);
  game_shuffle_orientation(g2);
  int test2 = !check_pieces(g1, g2);
  game_shuffle_orientation(g2);
  int test3 = !check_pieces(g1, g2);
  game_shuffle_orientation(g2);
  int test4 = !check_pieces(g1, g2);
  game_delete(g1);
  game_delete(g2);
  if (test1 || test2 || test3 || test4) {
    return EXIT_SUCCESS;
  }

  return EXIT_FAILURE;
}

int test_game_won() {

  direction dir[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {EAST, WEST, EAST, SOUTH, SOUTH},
      {EAST, SOUTH, SOUTH, NORTH, WEST},
      {NORTH, NORTH, EAST, WEST, SOUTH},
      {EAST, SOUTH, NORTH, SOUTH, NORTH},
      {EAST, NORTH, WEST, NORTH, NORTH}};

  game sol = game_default_solution();
  game sol2 = game_default_solution();
  game g = game_default();
  if (g == NULL || sol == NULL || sol2 == NULL) {
    return EXIT_FAILURE;
  }

  bool test1 = game_won(sol);
  bool test2 = !game_won(g);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if ((game_get_piece_shape(sol, i, j) != game_get_piece_shape(g, i, j)) ||
          (dir[i][j] != game_get_piece_orientation(sol, i, j))) {
        game_delete(sol);
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }

  game_play_move(sol2, 0, 0, 1);
  bool test3 = !game_won(sol2);
  game_delete(sol);
  game_delete(sol2);
  game_delete(g);
  if (test1 && test2 && test3) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}

int test_game_print(void) {
  game g = game_default();
  game_print(g);
  if (g == NULL) {
    game_delete(g);
    return EXIT_FAILURE;
  }
  game_delete(g);
  return EXIT_SUCCESS;
}

int main(int argcount, char *argv[]) {
  int test = EXIT_SUCCESS;
  if (argcount == 2) {
    if (strcmp(argv[1], "dummy") == 0) {
      test = test_dummy();
    } else if (strcmp(argv[1], "game_print") == 0) {
      test = test_game_print();
    } else if (strcmp(argv[1], "game_shuffle_orientation") == 0) {
      test = test_game_shuffle_orientation();
    } else if (strcmp(argv[1], "game_won") == 0) {
      test = test_game_won();
    } else if (strcmp(argv[1], "game_play_move") == 0) {
      test = test_game_play_move();
    } else if (strcmp(argv[1], "game_get_piece_orientation") == 0) {
      test = test_game_get_piece_orientation();
    } else if (strcmp(argv[1], "game_get_piece_shape") == 0) {
      test = test_game_get_piece_shape();
    } else if (strcmp(argv[1], "game_reset_orientation") == 0) {
      test = test_game_reset_orientation();
    } else {
      test = EXIT_FAILURE;
    }
  }
  if (test == EXIT_SUCCESS) {
    return test;
  }
  return EXIT_FAILURE;
}
