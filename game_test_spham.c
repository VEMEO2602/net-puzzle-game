#include "game.h"
#include "game_aux.h"
#include "game_tools.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool test_dummy() { return EXIT_SUCCESS; }

int test_game_new_empty() {
  game g = game_new_empty();
  game g2 = game_default();
  uint i_next;
  uint j_next;
  uint *pi_next = &i_next;
  uint *pj_next = &j_next;
  if (g == NULL || g2 == NULL) {
    return EXIT_FAILURE;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g2, i, j, EMPTY);
      game_set_piece_orientation(g2, i, j, NORTH);
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        game_delete(g2);
        return EXIT_FAILURE;
      }
    }
  }
  bool check = game_get_ajacent_square(g, 4, 4, EAST, pi_next, pj_next);
  bool check1 = game_get_ajacent_square(g, 0, 0, WEST, pi_next, pj_next);
  bool check2 = game_get_ajacent_square(g, 4, 0, SOUTH, pi_next, pj_next);
  bool check3 = game_get_ajacent_square(g, 0, 4, NORTH, pi_next, pj_next);

  if (check == true || check1 == true || check2 == true || check3 == true) {
    return EXIT_FAILURE;
  }
  if (!game_equal(g, g2, false)) {
    game_delete(g);
    game_delete(g2);

    return EXIT_FAILURE;
  }

  game_delete(g);
  game_delete(g2);

  return EXIT_SUCCESS;
}

// kiem tra game moi co dung defaul-size, kiem tra cac shape va orientation co
// dat dung
int test_game_new() {
  int n = DEFAULT_SIZE * DEFAULT_SIZE;
  shape shap[n];
  direction dir[n];
  for (int i = 0; i < n; i++) {
    dir[i] = NORTH;
    shap[i] = EMPTY;
  }
  game g1 = game_new(shap, dir);
  game g2 = game_new_empty();
  if (g1 == NULL || g2 == NULL) {
    return EXIT_FAILURE;
  }

  if (game_equal(g1, g2, true) == false) {
    game_delete(g1);
    game_delete(g2);
    return EXIT_FAILURE;
  }
  game_delete(g1);
  game_delete(g2);
  return EXIT_SUCCESS;
}

// so sanh game p duoc copy voi game g
int test_game_copy() {
  game g = game_default();
  game p = game_copy(g);
  if (g == NULL || p == NULL) {
    return EXIT_FAILURE;
  }
  if (game_equal(g, p, true) == false) {
    game_delete(g);
    game_delete(p);
    return EXIT_FAILURE;
  }
  game_delete(g);
  game_delete(p);
  return EXIT_SUCCESS;
}

// done game equal
int test_game_equal() {
  game g1 = game_default();
  game g2 = game_default();
  game g3 = game_default_solution();
  game g4 = game_default_solution();
  if (g1 == NULL || g2 == NULL || g3 == NULL || g4 == NULL) {
    return EXIT_FAILURE;
  }
  game_set_piece_orientation(g4, 2, 4, NORTH);
  if (!game_equal(g1, g2, false) || game_equal(g3, g4, false)) {
    game_delete(g1);
    game_delete(g2);
    game_delete(g4);
    game_delete(g3);
    return EXIT_FAILURE;
  }
  game_set_piece_shape(g1, 0, 0, TEE);
  if (game_equal(g2, g1, true) || !game_equal(g3, g4, true)) {
    game_delete(g1);
    game_delete(g2);
    game_delete(g4);
    game_delete(g3);
    return EXIT_FAILURE;
  }

  game_delete(g1);
  game_delete(g2);
  game_delete(g4);
  game_delete(g3);
  return EXIT_SUCCESS;
}

int test_game_delete() {
  game g = game_default();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_set_piece_shape() {
  game g = game_default();
  game g1 = game_new_empty();
  if (g == NULL || g1 == NULL) {
    return EXIT_FAILURE;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, EMPTY);
    }
  }
  if (game_equal(g, g1, true) == true) {
    game_delete(g);
    game_delete(g1);
    return EXIT_SUCCESS;
  }
  game_delete(g);
  game_delete(g1);
  return EXIT_FAILURE;
}

int test_game_set_piece_orientation() {
  game g = game_new_empty();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  game_set_piece_orientation(g, 0, 0, SOUTH);
  game_set_piece_orientation(g, 0, 1, EAST);
  if (game_get_piece_orientation(g, 0, 0) == SOUTH &&
      game_get_piece_orientation(g, 0, 1) == EAST &&
      game_get_piece_orientation(g, 0, 2) == NORTH) {
    game_delete(g);
    return EXIT_SUCCESS;
  }
  game_delete(g);
  return EXIT_FAILURE;
}
int test_game_save(void) {
  game g = game_default();
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  game g1 = game_default_solution();
  if (g1 == NULL) {
    game_delete(g);
    exit(EXIT_FAILURE);
  }
  char *name = "first.txt";
  char *name1 = "second.txt";
  game_save(g, name);
  game_save(g1, name1);
  game gbis = game_load("first.txt");
  if (gbis == NULL) {
    game_delete(g);
    game_delete(g1);
    exit(EXIT_FAILURE);
  }
  game g1bis = game_load("second.txt");
  if (g1bis == NULL) {
    game_delete(g);
    game_delete(g1);
    game_delete(gbis);
    exit(EXIT_FAILURE);
  }
  if (game_equal(g, gbis, true) && game_equal(g1, g1bis, true)) {
    game_delete(g);
    game_delete(g1);
    game_delete(gbis);
    game_delete(g1bis);
    return EXIT_SUCCESS;
  }
  game_delete(g);
  game_delete(g1);
  game_delete(gbis);
  game_delete(g1bis);
  return EXIT_FAILURE;
}
int test_game_load(void) {
  bool ok = true;
  game g = game_load("default.txt");
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  ok = ok && (game_get_piece_orientation(g, 0, 0) == EMPTY);
  ok = ok && (game_get_piece_orientation(g, 1, 0) == EMPTY);
  game_delete(g);
  if (ok == true) {
    return EXIT_SUCCESS;
  }
  return EXIT_SUCCESS;
}

int main(int argcount, char *argv[]) {
  int test = EXIT_SUCCESS;
  if (argcount == 2) {
    if (strcmp(argv[1], "dummy") == 0) {
      test = test_dummy();
    } else if (strcmp(argv[1], "game_new_empty") == 0) {
      test = test_game_new_empty();
    } else if (strcmp(argv[1], "game_new") == 0) {
      test = test_game_new();
    } else if (strcmp(argv[1], "game_copy") == 0) {
      test = test_game_copy();
    } else if (strcmp(argv[1], "game_equal") == 0) {
      test = test_game_equal();
    } else if (strcmp(argv[1], "game_delete") == 0) {
      test = test_game_delete();
    } else if (strcmp(argv[1], "game_set_piece_shape") == 0) {
      test = test_game_set_piece_shape();
    } else if (strcmp(argv[1], "game_set_piece_orientation") == 0) {
      test = test_game_set_piece_orientation();
    } else if (strcmp(argv[1], "game_save") == 0) {
      test = test_game_save();
    } else if (strcmp(argv[1], "game_load") == 0) {
      test = test_game_load();
    } else {
      test = EXIT_FAILURE;
    }
  }
  if (test == EXIT_SUCCESS) {
    return test;
  }
  return EXIT_FAILURE;
}
