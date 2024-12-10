#include "game_aux.h"
#include "game.h"
#include "game_struct.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void game_print(cgame g) {
  assert(g);
  printf("     ");
  for (uint j = 0; j < DEFAULT_SIZE; j++)
    printf("%d ", j);
  printf("\n");
  printf("     ");
  for (uint j = 0; j < 2 * DEFAULT_SIZE; j++)
    printf("-");
  printf("\n");
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    printf("  %d |", i);
    printf("|\n");
  }
  printf("     ");
  for (uint j = 0; j < 2 * DEFAULT_SIZE; j++)
    printf("-");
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
  game g = game_new_empty();

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      shape shap = default_shape[i][j];
      direction dir = directions[i][j];
      game_set_piece_shape(g, i, j, shap);
      game_set_piece_orientation(g, i, j, dir);
    }
  }

  return g;
}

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
  assert(g);
  assert(pi_next);
  assert(pj_next);
  if (i < 0 || j < 0 || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "out of bound");
    exit(EXIT_FAILURE);
  }

  switch (d) {
  case NORTH:
    if (i == 0) {
      return false;
    }
    *pi_next = i - 1;
    *pj_next = j;
    break;
  case SOUTH:
    if (i + 1 >= DEFAULT_SIZE) {
      return false;
    }
    *pi_next = i + 1;
    *pj_next = j;
    break;
  case WEST:
    if (j == 0) {
      return false;
    }
    *pi_next = i;
    *pj_next = j - 1;
    break;

  case EAST:
    if (j + 1 >= DEFAULT_SIZE) {
      return false;
    }
    *pi_next = i;
    *pj_next = j + 1;
    break;

  default:
    return false;
  }
  return true;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  assert(g);
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "out of bound");
    exit(EXIT_FAILURE);
  }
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
    } else {
      return false;
    }
  case CORNER:
    if (dir == d || (dir + 1) % NB_DIRS == d) {
      return true;
    } else {
      return false;
    }
  case TEE:
    if (dir == d || (dir + 1) % NB_DIRS == d || (dir + 3) % NB_DIRS == d) {
      return true;
    } else {
      return false;
    }
  default:
    return false;
  }
}
edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE || g == NULL) {
    fprintf(stderr, "Error: out of bound\n");
    exit(EXIT_FAILURE);
  }
  shape shape1 = game_get_piece_shape(g, i, j);
  uint *pi_next = (uint *)malloc(sizeof(uint));
  uint *pj_next = (uint *)malloc(sizeof(uint));
  if (pi_next == NULL || pj_next == NULL) {
    fprintf(stderr, "Error\n");
    exit(EXIT_FAILURE);
  }
  game_get_ajacent_square(g, i, j, d, pi_next, pj_next);
  if (*pi_next < 0 || *pi_next >= DEFAULT_SIZE || *pj_next < 0 ||
      *pj_next >= DEFAULT_SIZE) {
    return NOEDGE;
  }
  shape shape2 = game_get_piece_shape(g, *pi_next, *pj_next);
  if (shape1 == EMPTY) {
    if (game_has_half_edge(g, *pi_next, *pj_next, (d + 2) % NB_DIRS) == true) {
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
      game_has_half_edge(g, *pi_next, *pj_next, (d + 2) % NB_DIRS);
  if (has_half_edge1 && has_half_edge2) {
    return MATCH;
  } else if (!has_half_edge1 && !has_half_edge2) {
    return NOEDGE;
  } else {
    return MISMATCH;
  }
}
/*bool game_is_well_paired(cgame g) {
  if (g == NULL) {
    return false;
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (g->shape[i * DEFAULT_SIZE + j] != EMPTY) {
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
}*/

bool game_is_well_paired(cgame g) {
  if (g == NULL) {
    return false;
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (g->shape[i * DEFAULT_SIZE + j] != EMPTY) {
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

bool game_is_connected(cgame g) { return true; }
