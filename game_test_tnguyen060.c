#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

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

  shape shapes_empty[DEFAULT_SIZE * DEFAULT_SIZE] = {
      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY};

  direction orientations_empty[DEFAULT_SIZE * DEFAULT_SIZE] = {
      NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH,
      NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH,
      NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH};

  game g_empty = game_new(shapes_empty, orientations_empty);
  game g_non_empty = game_new_empty();
  game_shuffle_orientation(g_empty);
  game_shuffle_orientation(g_non_empty);
  if (!g_empty || !g_non_empty) {
    return EXIT_FAILURE;
  }

  // Shuffle orientations of g2 and check if it differs from g1
  game_shuffle_orientation(g2);
  int test1 = !check_pieces(g1, g2);
  if (!test1) {
    game_delete(g1);
    game_delete(g2);
    game_delete(g_empty);
    game_delete(g_non_empty);
    return EXIT_FAILURE;
  }

  // Shuffle orientations of g2 again and check if it differs from the previous
  // state
  game g3 = game_copy(g2);
  game_shuffle_orientation(g2);
  int test2 = !check_pieces(g1, g2);
  if (!test2) {
    game_delete(g1);
    game_delete(g2);
    game_delete(g3);
    game_delete(g_empty);
    game_delete(g_non_empty);
    return EXIT_FAILURE;
  }

  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  game_delete(g_empty);
  game_delete(g_non_empty);

  return (test1 && test2) ? EXIT_SUCCESS : EXIT_FAILURE;
}

int test_game_won() {
  shape shapes_empty[DEFAULT_SIZE * DEFAULT_SIZE] = {
      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY};

  direction orientations_empty[DEFAULT_SIZE * DEFAULT_SIZE] = {
      NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH,
      NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH,
      NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH};

  game g_empty = game_new(shapes_empty, orientations_empty);
  game g_non_empty = game_new_empty();
  if (!g_empty || !g_non_empty) {
    return EXIT_FAILURE;
  }
  if (!game_won(g_empty) || !game_won(g_non_empty)) {
    return EXIT_FAILURE;
  }

  shape shapes_solution[DEFAULT_SIZE * DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, TEE,     TEE,
      TEE,     TEE,      TEE,      ENDPOINT, ENDPOINT, TEE,     ENDPOINT,
      SEGMENT, ENDPOINT, TEE,      TEE,      CORNER,   SEGMENT, ENDPOINT,
      TEE,     ENDPOINT, ENDPOINT, ENDPOINT};
  direction directions_solution[DEFAULT_SIZE * DEFAULT_SIZE] = {
      EAST,  WEST,  EAST,  SOUTH, SOUTH, EAST,  SOUTH, SOUTH, NORTH,
      WEST,  NORTH, NORTH, EAST,  WEST,  SOUTH, EAST,  SOUTH, NORTH,
      SOUTH, NORTH, EAST,  NORTH, WEST,  NORTH, NORTH};

  game g_new_won = game_new(shapes_solution, directions_solution);
  game g_won = game_default_solution();

  if (!g_won || !g_new_won) {
    return EXIT_FAILURE;
  }
  if (!game_won(g_won) || !game_won(g_new_won)) {
    game_delete(g_won);
    game_delete(g_new_won);
    return EXIT_FAILURE;
  }

  shape shapes_default[DEFAULT_SIZE * DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, TEE,     TEE,
      TEE,     TEE,      TEE,      ENDPOINT, ENDPOINT, TEE,     ENDPOINT,
      SEGMENT, ENDPOINT, TEE,      TEE,      CORNER,   SEGMENT, ENDPOINT,
      TEE,     ENDPOINT, ENDPOINT, ENDPOINT};

  direction directions_default[DEFAULT_SIZE * DEFAULT_SIZE] = {
      WEST, NORTH, WEST,  NORTH, SOUTH, SOUTH, WEST,  NORTH, EAST,
      EAST, EAST,  NORTH, WEST,  WEST,  EAST,  SOUTH, SOUTH, NORTH,
      WEST, NORTH, EAST,  WEST,  SOUTH, EAST,  SOUTH};
  game g_new_default = game_new(shapes_default, directions_default);
  game g_default = game_default();

  if (!g_default || !g_new_default) {
    return EXIT_FAILURE;
  }
  if (game_won(g_default) || game_won(g_new_default)) {
    game_delete(g_default);
    game_delete(g_new_default);
    return EXIT_FAILURE;
  }
  game_delete(g_new_won);
  game_delete(g_won);
  game_delete(g_new_default);
  game_delete(g_default);

  return EXIT_SUCCESS;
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

// new test add-in
int test_game_nb_cols() {
  game g = game_new_empty_ext(5, 6, true);
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  uint nb_cols = game_nb_cols(g);
  if (nb_cols == 6) {
    game_delete(g);
    return EXIT_SUCCESS;
  }
  game_delete(g);
  return EXIT_FAILURE;
}

int test_game_nb_rows() {
  game g = game_new_empty_ext(5, 6, true);
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  uint nb_rows = game_nb_rows(g);
  if (nb_rows == 5) {
    game_delete(g);
    return EXIT_SUCCESS;
  }
  game_delete(g);
  return EXIT_FAILURE;
}

int test_game_is_wrapping() {
  game g1 = game_new_ext(5, 5, NULL, NULL, true);
  game g2 = game_new_ext(5, 5, NULL, NULL, false);
  bool test1 = game_is_wrapping(g1);
  bool test2 = game_is_wrapping(g2);
  if (test1 == true && test2 == false) {
    game_delete(g1);
    game_delete(g2);
    return EXIT_SUCCESS;
  }
  game_delete(g1);
  game_delete(g2);
  return EXIT_FAILURE;
}

int test_game_undo() {
  uint nb_rows = 5;
  uint nb_cols = 6;
  game g = game_new_empty_ext(nb_rows, nb_cols,
                              false); // Grille rectangulaire sans wrapping
  if (g == NULL) {
    return EXIT_FAILURE;
  }

  // Initial state
  shape initial_shape = game_get_piece_shape(g, 0, 0);
  direction initial_direction = game_get_piece_orientation(g, 0, 0);

  // Perform a move
  game_play_move(g, 0, 0, 1); // Rotate clockwise
  shape shape_after_move = game_get_piece_shape(g, 0, 0);
  direction direction_after_move = game_get_piece_orientation(g, 0, 0);

  // Verify the move
  if (shape_after_move != initial_shape ||
      direction_after_move == initial_direction) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  // Undo the move
  game_undo(g);
  shape shape_after_undo = game_get_piece_shape(g, 0, 0);
  direction direction_after_undo = game_get_piece_orientation(g, 0, 0);

  // Verify the undo
  if (shape_after_undo != initial_shape ||
      direction_after_undo != initial_direction) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_redo() {
  uint nb_rows = 5;
  uint nb_cols = 6;
  game g = game_new_empty_ext(nb_rows, nb_cols,
                              false); // Grille rectangulaire sans wrapping
  if (g == NULL) {
    return EXIT_FAILURE;
  }

  // Initial state
  shape initial_shape = game_get_piece_shape(g, 0, 0);
  direction initial_direction = game_get_piece_orientation(g, 0, 0);

  // Perform a move
  game_play_move(g, 0, 0, 1); // Rotate clockwise
  shape shape_after_move = game_get_piece_shape(g, 0, 0);
  direction direction_after_move = game_get_piece_orientation(g, 0, 0);

  // Verify the move
  if (shape_after_move != initial_shape ||
      direction_after_move == initial_direction) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  // Undo the move
  game_undo(g);
  shape shape_after_undo = game_get_piece_shape(g, 0, 0);
  direction direction_after_undo = game_get_piece_orientation(g, 0, 0);

  // Verify the undo
  if (shape_after_undo != initial_shape ||
      direction_after_undo != initial_direction) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  // Redo the move
  game_redo(g);
  shape shape_after_redo = game_get_piece_shape(g, 0, 0);
  direction direction_after_redo = game_get_piece_orientation(g, 0, 0);

  // Verify the redo
  if (shape_after_redo != shape_after_move ||
      direction_after_redo != direction_after_move) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_new_ext() {
  shape shapes[DEFAULT_SIZE * DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, TEE,     TEE,
      TEE,     TEE,      TEE,      ENDPOINT, ENDPOINT, TEE,     ENDPOINT,
      SEGMENT, ENDPOINT, TEE,      TEE,      CORNER,   SEGMENT, ENDPOINT,
      TEE,     ENDPOINT, ENDPOINT, ENDPOINT};

  direction orientations[DEFAULT_SIZE * DEFAULT_SIZE] = {
      WEST, NORTH, WEST,  NORTH, SOUTH, SOUTH, WEST,  NORTH, EAST,
      EAST, EAST,  NORTH, WEST,  WEST,  EAST,  SOUTH, SOUTH, NORTH,
      WEST, NORTH, EAST,  WEST,  SOUTH, EAST,  SOUTH};

  game g = game_new(shapes, orientations);
  if (g == NULL) {
    return EXIT_FAILURE;
  }

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != shapes[i * DEFAULT_SIZE + j] ||
          game_get_piece_orientation(g, i, j) !=
              orientations[i * DEFAULT_SIZE + j]) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }

  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_new_empty_ext() {
  game g = game_new_empty();
  if (g == NULL) {
    return EXIT_FAILURE;
  }

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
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
      // new test
    } else if (strcmp(argv[1], "game_nb_cols") == 0) {
      test = test_game_nb_cols();
    } else if (strcmp(argv[1], "game_nb_rows") == 0) {
      test = test_game_nb_rows();
    } else if (strcmp(argv[1], "game_is_wrapping") == 0) {
      test = test_game_is_wrapping();
    } else if (strcmp(argv[1], "game_redo") == 0) {
      test = test_game_redo();
    } else if (strcmp(argv[1], "game_undo") == 0) {
      test = test_game_undo();
    } else if (strcmp(argv[1], "game_new_ext") == 0) {
      test = test_game_new_ext();
    } else if (strcmp(argv[1], "game_new_empty_ext") == 0) {
      test = test_game_new_empty_ext();
    } else {
      test = EXIT_FAILURE;
    }
  }
  if (test == EXIT_SUCCESS) {
    return test;
  }
  return EXIT_FAILURE;
}
