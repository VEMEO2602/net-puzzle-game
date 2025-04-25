#include "game_tools.h"
#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define N 4

// @copyright University of Bordeaux. All rights reserved, 2024.

/* ************************************************************************** */

/** @brief Hard-coding of pieces (shape & orientation) in an integer array.
 * @details The 4 least significant bits encode the presence of an half-edge in
 * the N-E-S-W directions (in that order). Thus, binary coding 1100 represents
 * the piece "└" (a corner in north orientation).
 */
static uint _code[NB_SHAPES][NB_DIRS] = {
    {0b0000, 0b0000, 0b0000, 0b0000}, // EMPTY {" ", " ", " ", " "}
    {0b1000, 0b0100, 0b0010, 0b0001}, // ENDPOINT {"^", ">", "v", "<"},
    {0b1010, 0b0101, 0b1010, 0b0101}, // SEGMENT {"|", "-", "|", "-"},
    {0b1100, 0b0110, 0b0011, 0b1001}, // CORNER {"└", "┌", "┐", "┘"}
    {0b1101, 0b1110, 0b0111, 0b1011}, // TEE {"┴", "├", "┬", "┤"}
    {0b1111, 0b1111, 0b1111, 0b1111}  // CROSS {"+", "+", "+", "+"}
};

/* ************************************************************************** */

/** encode a shape and an orientation into an integer code */
static uint _encode_shape(shape s, direction o) { return _code[s][o]; }

/* ************************************************************************** */

/** decode an integer code into a shape and an orientation */
static bool _decode_shape(uint code, shape *s, direction *o) {
  assert(code >= 0 && code < 16);
  assert(s);
  assert(o);
  for (int i = 0; i < NB_SHAPES; i++)
    for (int j = 0; j < NB_DIRS; j++)
      if (code == _code[i][j]) {
        *s = i;
        *o = j;
        return true;
      }
  return false;
}

/* ************************************************************************** */

/** add an half-edge in the direction d */
static void _add_half_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  shape s = game_get_piece_shape(g, i, j);
  direction o = game_get_piece_orientation(g, i, j);
  uint code = _encode_shape(s, o);
  uint mask = 0b1000 >> d;    // mask with half-edge in the direction d
  assert((code & mask) == 0); // check there is no half-edge in the direction d
  uint newcode = code | mask; // add the half-edge in the direction d
  shape news;
  direction newo;
  bool ok = _decode_shape(newcode, &news, &newo);
  assert(ok);
  game_set_piece_shape(g, i, j, news);
  game_set_piece_orientation(g, i, j, newo);
}

/* ************************************************************************** */

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

/* ************************************************************************** */

/**
 * @brief Add an edge between two adjacent squares.
 * @details This is done by modifying the pieces of the two adjacent squares.
 * More precisely, we add an half-edge to each adjacent square, so as to build
 * an edge between these two squares.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction of the adjacent square
 * @pre @p g must be a valid pointer toward a game structure.
 * @pre @p i < game height
 * @pre @p j < game width
 * @return true if an edge can be added, false otherwise
 */
static bool _add_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  uint nexti, nextj;
  bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
  if (!next)
    return false;

  // check if the two half-edges are free
  bool he = game_has_half_edge(g, i, j, d);
  if (he)
    return false;
  bool next_he = game_has_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));
  if (next_he)
    return false;

  _add_half_edge(g, i, j, d);
  _add_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));

  return true;
}

/* ************************************************************************** */

game game_load(char *ame) {
  if (ame == NULL) {
    fprintf(stderr, "failed...\n");
    return NULL;
  }

  FILE *f = fopen(ame, "r");
  if (f == NULL) {
    fprintf(stderr, "failed...\n");
    return NULL;
  }

  uint nb_rows, nb_cols;
  int wrapping;
  if (fscanf(f, "%u %u %d\n", &nb_rows, &nb_cols, &wrapping) != 3) {
    fprintf(stderr, "failed...\n");
    fclose(f);
    return NULL;
  }

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g == NULL) {
    fclose(f);
    return NULL;
  }

  char shape, dir;
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      fscanf(f, " %c%c", &shape, &dir);

      switch (shape) {
      case 'E':
        game_set_piece_shape(g, i, j, EMPTY);
        break;
      case 'N':
        game_set_piece_shape(g, i, j, ENDPOINT);
        break;
      case 'S':
        game_set_piece_shape(g, i, j, SEGMENT);
        break;
      case 'C':
        game_set_piece_shape(g, i, j, CORNER);
        break;
      case 'T':
        game_set_piece_shape(g, i, j, TEE);
        break;
      case 'X':
        game_set_piece_shape(g, i, j, CROSS);
        break;
      }

      switch (dir) {
      case 'N':
        game_set_piece_orientation(g, i, j, NORTH);
        break;
      case 'E':
        game_set_piece_orientation(g, i, j, EAST);
        break;
      case 'S':
        game_set_piece_orientation(g, i, j, SOUTH);
        break;
      case 'W':
        game_set_piece_orientation(g, i, j, WEST);
        break;
      }
    }
  }

  fclose(f);
  return g;
}

void game_save(cgame g, char *ame) {
  FILE *file = fopen(ame, "w");
  if (file == NULL) {
    fprintf(stderr, "Failed to open file for writing\n");
    exit(EXIT_FAILURE);
  }

  fprintf(file, "%u %u %d\n", g->nb_rows, g->nb_cols, g->wrapping);

  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {

      char shape = ' ';
      switch (game_get_piece_shape(g, i, j)) {
      case EMPTY:
        shape = 'E';
        break;
      case ENDPOINT:
        shape = 'N';
        break;
      case SEGMENT:
        shape = 'S';
        break;
      case CORNER:
        shape = 'C';
        break;
      case TEE:
        shape = 'T';
        break;
      case CROSS:
        shape = 'X';
        break;
      default:
        break;
      }

      char direction = ' ';
      switch (game_get_piece_orientation(g, i, j)) {
      case NORTH:
        direction = 'N';
        break;
      case EAST:
        direction = 'E';
        break;
      case SOUTH:
        direction = 'S';
        break;
      case WEST:
        direction = 'W';
        break;
      default:
        break;
      }

      fprintf(file, "%c%c ", shape, direction);
    }
    fprintf(file, "\n");
  }

  fclose(file);
}

void get_random_non_null_cell(game g, uint *row, uint *col, uint nb_rows,
                              uint nb_cols) {
  do {

    *row = (((double)rand() * nb_rows) / RAND_MAX);
    *col = (((double)rand() * nb_cols) / RAND_MAX);
  } while (game_get_piece_shape(g, *row, *col) ==
           EMPTY); // Repeat if the cell is empty
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (!g)
    return NULL;

  uint start_i = rand() % nb_rows;
  uint start_j = rand() % nb_cols;
  uint d = (((double)rand() * NB_DIRS) / RAND_MAX);
  uint pi_next, pj_next;

  if (game_get_ajacent_square(g, start_i, start_j, d, &pi_next, &pj_next)) {
    game_set_piece_shape(g, start_i, start_j, ENDPOINT);
    game_set_piece_orientation(g, start_i, start_j, d);
    game_set_piece_shape(g, pi_next, pj_next, ENDPOINT);
    game_set_piece_orientation(g, pi_next, pj_next, (d + 2) % NB_DIRS);
  }

  // Add remaining pieces
  uint pieces_added = 2;
  while (pieces_added < nb_rows * nb_cols - nb_empty) {
    uint row, col;
    get_random_non_null_cell(g, &row, &col, nb_rows, nb_cols);
    d = rand() % NB_DIRS;

    if (game_get_ajacent_square(g, row, col, d, &pi_next, &pj_next)) {
      if (game_get_piece_shape(g, pi_next, pj_next) != EMPTY) {
        continue;
      }
      bool ok = _add_edge(g, row, col, d);
      if (ok) {
        game_set_piece_shape(g, pi_next, pj_next, ENDPOINT);
        game_set_piece_orientation(g, pi_next, pj_next, (d + 2) % NB_DIRS);
        pieces_added++;
      }
    }
  }

  // Add cycles
  uint i = 0;
  while (i < nb_extra) {
    uint row, col;
    get_random_non_null_cell(g, &row, &col, nb_rows, nb_cols);
    d = rand() % NB_DIRS;

    if (game_get_ajacent_square(g, row, col, d, &pi_next, &pj_next)) {
      if (game_get_piece_shape(g, pi_next, pj_next) == EMPTY) {
        continue;
      }
      bool ok = _add_edge(g, row, col, d);
      if (ok)
        i++;
    }
  }
  game_shuffle_orientation(g);
  return g;
}
/* ************************ GAME SOLVE
 * ************************************************** */

/*static void game_solve_rec(game g, uint pos, uint *count, bool first) {
  int nb_cols = game_nb_cols(g);
  int nb_rows = game_nb_rows(g);

  if (pos == nb_cols * nb_rows) {
    if (game_won(g)) {
      (*count)++;
      if (first)
        return;
    }
    return;
  }
  uint posrow = pos / nb_cols;
  uint poscol = pos % nb_cols;

  if (game_get_piece_shape(g, posrow, poscol) != EMPTY) {
    game_solve_rec(g, pos + 1, count, first);
    return;
  }

  for (shape s = ENDPOINT; s < NB_SHAPES; s++) {
    for (direction d = NORTH; d < NB_DIRS; d++) {
      game_set_piece_shape(g, posrow, poscol, s);
      game_set_piece_orientation(g, posrow, poscol, d);

      game_solve_rec(g, pos + 1, count, first);
      if (first && (*count == 1)) {
        return;
      }
    }
  }
  game_set_piece_shape(g, posrow, poscol, EMPTY);
}

bool game_solve(game g) {
  uint nb = 0;
  if (game_nb_solutions(g) == 0) {
    return false;
  }
  game_solve_rec(g, 0, &nb, true);
  return true;
}


uint game_nb_solutions(cgame g) {
  game g1 = game_copy(g);
  uint nb = 0;
  game_solve_rec(g1, 0, &nb, false);
  game_delete(g1);
  return nb;
}*/

/**************************************************************************** */
// apply orientation to the game, if true print in dir
bool printWord(game g, direction *dir) {
  if (!g || !dir)
    return false;

  game g_copy = game_copy(g);
  if (!g_copy)
    return false;

  // Apply orientations to copy
  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      game_set_piece_orientation(g_copy, i, j, dir[i * g->nb_cols + j]);
      if (game_check_edge(g_copy, i, j, NORTH) == MISMATCH ||
          game_check_edge(g_copy, i, j, WEST) == MISMATCH) {
        game_delete(g_copy);
        return false;
      }
    }
  }

  bool ok = game_won(g_copy);
  game_delete(g_copy);
  return ok;
}

// fixed
// Gen all possible orientations for the game
// optimized, check for the edge status before call recursion
void genDirs(game g, int pos, direction *dir, uint *count, bool *found) {
  if (!g || !dir || !count || !found)
    return;

  // If solution already found, stop recursion
  if (*found)
    return;

  // Base case: we've filled all positions
  if (pos == g->nb_cols * g->nb_rows) {
    (*count)++;
    if (printWord(g, dir)) {
      // Found solution - apply it to the game
      for (uint i = 0; i < g->nb_rows; i++) {
        for (uint j = 0; j < g->nb_cols; j++) {
          game_set_piece_orientation(g, i, j, dir[i * g->nb_cols + j]);
        }
      }
      *found = true;
    }
    return;
  }

  // empty cases
  if (game_get_piece_shape(g, pos / g->nb_cols, pos % g->nb_cols) == EMPTY) {
    genDirs(g, pos + 1, dir, count, found);
    return;
  }
  // Try each direction
  for (direction value = 0; value < NB_DIRS && !(*found); value++) {
    dir[pos] = value;
    game_set_piece_orientation(g, pos / g->nb_cols, pos % g->nb_cols, value);
    bool yes = true;
    if (pos / g->nb_cols > 0 &&
        game_check_edge(g, pos / g->nb_cols, pos % g->nb_cols, NORTH) ==
            MISMATCH) {
      yes = false;
    }
    if (pos % g->nb_cols > 0 &&
        game_check_edge(g, pos / g->nb_cols, pos % g->nb_cols, WEST) ==
            MISMATCH) {
      yes = false;
    }
    if (yes)
      genDirs(g, pos + 1, dir, count, found);
  }
}

bool game_solve(game g) {
  if (!g)
    return false;

  game g_copy = game_copy(g);
  if (!g_copy)
    return false;

  direction *dir = malloc(g->nb_rows * g->nb_cols * sizeof(direction));
  if (!dir) {
    game_delete(g_copy);
    return false;
  }

  uint nbwords = 0;
  bool found = false;

  // Initialize directions array
  for (int k = 0; k < g->nb_rows * g->nb_cols; k++) {
    dir[k] = 0;
  }

  genDirs(g, 0, dir, &nbwords, &found);

  printf("=> %d solutions generated (of length %d)\n", nbwords,
         g->nb_rows * g->nb_cols);

  if (found) {
    // Print the solution
    for (uint i = 0; i < g->nb_rows; i++) {
      for (uint j = 0; j < g->nb_cols; j++) {
        printf("%d ", game_get_piece_orientation(g, i, j));
      }
      printf("\n");
    }
  }

  free(dir);
  game_delete(g_copy);
  return found;
}

/**************************************************************************** */

bool isTheSame(game g, uint row, uint col) {
  shape s = game_get_piece_shape(g, row, col);
  return (s == SEGMENT || s == CROSS);
}

void nb_genDirs(game g, int pos, direction *dir, uint *count) {
  if (!g || !dir || !count)
    return;

  // Base case: array is full
  if (pos == g->nb_cols * g->nb_rows) {
    if (printWord(g, dir)) {
      (*count)++;
    }
    return;
  }

  uint row = pos / g->nb_cols; // calculate acutal row and col from pos
  uint col = pos % g->nb_cols;

  // Skip empty
  if (game_get_piece_shape(g, row, col) == EMPTY) {
    nb_genDirs(g, pos + 1, dir, count);
    return;
  }

  // handle mirror pieces
  if (isTheSame(g, row, col)) {
    // SEGMENT: only try NORTH and EAST
    // CROSS: only try NORTH
    uint max_dirs;
    if (game_get_piece_shape(g, row, col) == SEGMENT) {
      max_dirs = 2;
    } else {
      max_dirs = 1;
    }

    for (direction value = 0; value < max_dirs; value++) {
      dir[pos] = value;
      game_set_piece_orientation(g, row, col, value); /// try each orientation

      bool valid = true;
      // Check only NORTH and WEST edges
      if (row > 0 && game_check_edge(g, row, col, NORTH) == MISMATCH) {
        valid = false;
      }
      if (col > 0 && game_check_edge(g, row, col, WEST) == MISMATCH) {
        valid = false;
      }

      if (valid) {
        nb_genDirs(g, pos + 1, dir, count);
      }
    }
  } else {
    // normal pieces: try all directions
    for (direction value = 0; value < NB_DIRS; value++) {
      dir[pos] = value;
      game_set_piece_orientation(g, row, col, value);

      bool valid = true;
      // check only NORTH and WEST edges
      if (row > 0 && game_check_edge(g, row, col, NORTH) == MISMATCH) {
        valid = false;
      }
      if (col > 0 && game_check_edge(g, row, col, WEST) == MISMATCH) {
        valid = false;
      }

      if (valid) {
        nb_genDirs(g, pos + 1, dir, count);
      }
    }
  }
}

uint game_nb_solutions(cgame g) {
  if (!g)
    return 0; // Add null check

  direction *dir = malloc(g->nb_rows * g->nb_cols * sizeof(direction));
  if (!dir)
    return 0; // allocation failure

  uint nbwords = 0;
  game g_side = game_copy(g);
  if (!g_side) { // error copying game
    free(dir);
    return 0;
  }

  // Initialize directions array
  memset(dir, 0, g->nb_rows * g->nb_cols * sizeof(direction));

  nb_genDirs(g_side, 0, dir, &nbwords);
  printf("=> %u solutions generated (of length %u)\n", nbwords,
         g->nb_rows * g->nb_cols);

  // clean
  game_delete(g_side);
  free(dir);
  return nbwords;
}