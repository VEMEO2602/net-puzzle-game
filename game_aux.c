#include "game_aux.h"
#include "game.h"
#include "game_struct.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#define MAX_DISPLAY_SIZE 10

char get_char(shape s, direction d) {
  /*|          |  N  |  E  |  S  |  W  |
  | -------- | --- | --- | --- | --- |
  | endpoint |  ^  |  >  |  v  |  <  |
  | segment  |  |  |  -  |  |  |  -  |
  | corner   |  L  |  J  |  r  |  7  |
  | tee      |  T  |  F  |  n  |  t  |*/
  char c = ' ';
  if (s == ENDPOINT) {
    switch (d) {
    case NORTH:
      c = '^';
      break;
    case EAST:
      c = '>';
      break;
    case SOUTH:
      c = 'v';
      break;
    case WEST:
      c = '<';
      break;
    default:
      break;
    }
  } else if (s == SEGMENT) {
    if (d == NORTH || d == SOUTH) {
      c = '|';
    } else if (d == EAST || d == WEST) {
      c = '-';
    }
  } else if (s == CORNER) {
    switch (d) {
    case NORTH:
      c = 'L';
      break;
    case EAST:
      c = 'J';
      break;
    case SOUTH:
      c = 'r';
      break;
    case WEST:
      c = '7';
      break;
    default:
      break;
    }
  } else if (s == TEE) {
    switch (d) {
    case NORTH:
      c = 'T';
      break;
    case EAST:
      c = 'F';
      break;
    case SOUTH:
      c = 'n';
      break;
    case WEST:
      c = 't';
      break;
    default:
      break;
    }
  }
  return c;
}
void game_print(cgame g) {
  assert(g);
  uint max_height =
      (g->height > MAX_DISPLAY_SIZE) ? MAX_DISPLAY_SIZE : g->height;
  uint max_width = (g->width > MAX_DISPLAY_SIZE) ? MAX_DISPLAY_SIZE : g->width;

  printf("     ");
  for (uint j = 0; j < max_width; j++)
    printf("%d ", j);
  printf("\n");
  printf("     ");
  for (uint j = 0; j < max_width; j++)
    printf("--");
  printf("\n");
  for (uint i = 0; i < max_height; i++) {
    printf("  %d |", i);
    for (uint j = 0; j < max_width; j++) {
      char c = get_char(game_get_piece_shape(g, i, j),
                        game_get_piece_orientation(g, i, j));
      printf("%c ", c);
    }
    printf("|\n");
  }
  printf("     ");
  for (uint j = 0; j < max_width; j++)
    printf("--");
  printf("\n");
}

static shape default_shape[DEFAULT_SIZE][DEFAULT_SIZE] = {
    {CORNER, ENDPOINT, ENDPOINT, CORNER, ENDPOINT},
    {TEE, TEE, TEE, TEE, TEE},
    {ENDPOINT, ENDPOINT, TEE, ENDPOINT, SEGMENT},
    {ENDPOINT, TEE, TEE, CORNER, SEGMENT},
    {ENDPOINT, TEE, ENDPOINT, ENDPOINT, ENDPOINT}};
static direction directions[DEFAULT_SIZE][DEFAULT_SIZE] = {
    {WEST, NORTH, WEST, NORTH, SOUTH},
    {SOUTH, WEST, NORTH, EAST, EAST},
    {EAST, NORTH, WEST, WEST, EAST},
    {SOUTH, SOUTH, NORTH, WEST, NORTH},
    {EAST, WEST, SOUTH, EAST, SOUTH}};

game game_default(void) {
  game g = game_new(default_shape, directions);
  /*for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      shape shap = default_shape[i][j];
      direction dir = directions[i][j];
      game_set_piece_shape(g, i, j, shap);
      game_set_piece_orientation(g, i, j, dir);
    }
  }*/
  return g;
}
// sua default

game game_default_solution(void) {
  direction dir[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {EAST, WEST, EAST, SOUTH, SOUTH},
      {EAST, SOUTH, SOUTH, NORTH, WEST},
      {NORTH, NORTH, EAST, WEST, SOUTH},
      {EAST, SOUTH, NORTH, SOUTH, NORTH},
      {EAST, NORTH, WEST, NORTH, NORTH}};

  game g = game_new_empty();
  if (g == NULL) {
    fprintf(stderr, "failed to create new game");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      g->direction[i * DEFAULT_SIZE + j] = dir[i][j];
      g->shape[i * DEFAULT_SIZE + j] = default_shape[i][j];
    }
  }
  return g;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint *pi_next, uint *pj_next) {
  if (g == NULL || pi_next == NULL || pj_next == NULL) {
    fprintf(stderr, "Error: Invalid input parameters.\n");
    return false;
  }
  if (i >= g->height || j >= g->width) {
    fprintf(stderr, "Error: Input coordinates out of bounds (i=%u, j=%u).\n", i,
            j);
    if (pi_next)
      *pi_next = UINT_MAX;
    if (pj_next)
      *pj_next = UINT_MAX;
    return false;
  }

  switch (d) {
  case NORTH:
    *pi_next = (i == 0) ? (g->wrapping ? g->height - 1 : UINT_MAX) : i - 1;
    *pj_next = j;
    break;

  case SOUTH:
    *pi_next = (i == g->height - 1) ? (g->wrapping ? 0 : UINT_MAX) : i + 1;
    *pj_next = j;
    break;

  case WEST:
    *pi_next = i;
    *pj_next = (j == 0) ? (g->wrapping ? g->width - 1 : UINT_MAX) : j - 1;
    break;

  case EAST:
    *pi_next = i;
    *pj_next = (j == g->width - 1) ? (g->wrapping ? 0 : UINT_MAX) : j + 1;
    break;

  default:
    fprintf(stderr, "Error: Invalid direction.\n");
    return false;
  }
  if (!g->wrapping && (*pi_next == UINT_MAX || *pj_next == UINT_MAX)) {
    /*fprintf(stderr,
            "Error: Adjacent square out of bounds (pi_next=%u, pj_next=%u).\n",
            *pi_next, *pj_next);*/
    return false;
  }

  return true;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  assert(g);
  assert(i < g->height);
  assert(j < g->width);
  shape p = game_get_piece_shape(g, i, j);
  direction dir = game_get_piece_orientation(g, i, j);
  if (p == EMPTY || dir < 0 || dir >= NB_DIRS) {
    return false;
  }

  switch (p) {
  case ENDPOINT:
    return (dir == d);
  case SEGMENT:
    if (dir == d || (dir + 2) % NB_DIRS == d) {
      return true;
    }
    return false;
  case CORNER:
    if (dir == d || (dir + 1) % NB_DIRS == d) {
      return true;
    }
    return false;

  case TEE:
    if (dir == d || (dir + 1) % NB_DIRS == d || (dir + 3) % NB_DIRS == d) {
      return true;
    }
    return false;

  case CROSS:
    return true;

  default:
    return false;
  }
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  assert(g);
  assert(i < g->height);
  assert(j < g->width);

  shape shape1 = game_get_piece_shape(g, i, j);
  uint pi_next, pj_next;

  if (!game_get_ajacent_square(g, i, j, d, &pi_next, &pj_next)) {
    if (game_has_half_edge(g, i, j, d)) {
      return MISMATCH;
    } else {
      return NOEDGE;
    }
  }

  shape shape2 = game_get_piece_shape(g, pi_next, pj_next);
  if (shape1 == EMPTY) {
    if (game_has_half_edge(g, pi_next, pj_next, (d + 2) % NB_DIRS) == true) {
      return MISMATCH;
    }
    return NOEDGE;
  }
  if (shape2 == EMPTY) {
    if (game_has_half_edge(g, i, j, d) == true) {
      return MISMATCH;
    }
    return NOEDGE;
  }

  bool has_half_edge1 = game_has_half_edge(g, i, j, d);
  bool has_half_edge2 =
      game_has_half_edge(g, pi_next, pj_next, (d + 2) % NB_DIRS);

  if (has_half_edge1 && has_half_edge2) {
    return MATCH;
  } else if (!has_half_edge1 && !has_half_edge2) {
    return NOEDGE;
  } else {
    return MISMATCH;
  }
}

bool game_is_well_paired(cgame g) {
  if (g == NULL) {
    return false;
  }
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      if (g->shape[i * g->width + j] != EMPTY) {
        if (game_check_edge(g, i, j, NORTH) == MISMATCH ||
            game_check_edge(g, i, j, EAST) == MISMATCH ||
            game_check_edge(g, i, j, SOUTH) == MISMATCH ||
            game_check_edge(g, i, j, WEST) == MISMATCH) {
          return false;
        }
      }
    }
  }

  return true;
}

// bool game_is_well_paired(cgame g) {
//   uint width = g->width;
//   uint height = g->height;
//   assert(g);
//   for (uint i = 0; i < width; i++) {
//     for (uint j = 0; j < height; j++) {
//       for (direction d = NORTH; d < NB_DIRS; d++) {
//         if (game_check_edge(g, i, j, d) == MISMATCH) return false;
//       }
//     }
//   }
//   return true;
// }

bool game_is_connected(cgame g) {
  if (g == NULL) {
    return false;
  }

  bool is_square_visited[g->height][g->width];
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      is_square_visited[i][j] = false;
    }
  }

  int row_offsets[] = {-1, 0, 1, 0};    // Changes in row
  int column_offsets[] = {0, 1, 0, -1}; // Changes in column

  bool is_starting_square_found = false;
  int start_row = -1, start_column = -1;
  for (int row = 0; row < g->height && !is_starting_square_found; row++) {
    for (int column = 0; column < g->width && !is_starting_square_found;
         column++) {
      if (game_get_piece_shape(g, row, column) != EMPTY) {
        start_row = row;
        start_column = column;
        is_starting_square_found = true;
      }
    }
  }

  if (!is_starting_square_found) {
    return false;
  }

  queue *stack = queue_new();
  int *start_point = malloc(2 * sizeof(int));
  start_point[0] = start_row;
  start_point[1] = start_column;
  queue_push_head(stack, start_point);
  is_square_visited[start_row][start_column] = true;

  while (!queue_is_empty(stack)) {
    int *point = queue_pop_head(stack);
    int current_row = point[0];
    int current_column = point[1];
    free(point);

    for (int direction = 0; direction < NB_DIRS; direction++) {
      int neighbor_row = current_row + row_offsets[direction];
      int neighbor_column = current_column + column_offsets[direction];

      if (neighbor_row >= 0 && neighbor_row < g->height &&
          neighbor_column >= 0 && neighbor_column < g->width &&
          !is_square_visited[neighbor_row][neighbor_column] &&
          game_check_edge(g, current_row, current_column, direction) == MATCH) {
        int *new_point = malloc(2 * sizeof(int));
        new_point[0] = neighbor_row;
        new_point[1] = neighbor_column;
        queue_push_head(stack, new_point);
        is_square_visited[neighbor_row][neighbor_column] = true;
      }
    }
  }

  for (int row = 0; row < g->height; row++) {
    for (int column = 0; column < g->width; column++) {
      if (game_get_piece_shape(g, row, column) != EMPTY &&
          !is_square_visited[row][column]) {
        queue_free(stack);
        return false;
      }
    }
  }

  queue_free(stack);
  return true;
}
