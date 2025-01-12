#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_private.h"
#include "game_struct.h"

#include "queue.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

game game_new_empty(void) {
  return game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false);
}

game game_new(shape *shapes, direction *orientation) {
  return game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, shapes, orientation, false);
}

game game_copy(cgame g) {
  assert(g);
  game g_copy = game_new_empty_ext(g->height, g->width, g->wrapping);
  assert(g_copy);
  // g_copy->redo_stack = g->redo_stack;
  // g_copy->undo_stack = g->undo_stack;

  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      g_copy->shape[i * g->width + j] = g->shape[i * g->width + j];
      g_copy->direction[i * g->width + j] = g->direction[i * g->width + j];
    }
  }
  return g_copy;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  assert(g1);
  assert(g2);
  if (g1->height != g2->height || g1->width != g2->width ||
      g1->wrapping != g2->wrapping) {
    return false;
  }

  for (int i = 0; i < g1->height; i++) {
    for (int j = 0; j < g1->width; j++) {
      if (g1->shape[i * g1->width + j] != g2->shape[i * g2->width + j]) {
        return false;
      }
      if (!ignore_orientation) {
        if (g1->direction[i * g1->width + j] !=
            g2->direction[i * g2->width + j]) {
          return false;
        }
      }
    }
  }
  return true;
}
// delete
void game_delete(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  free(g->shape);
  free(g->direction);
  queue_free_full(g->undo_stack, free);
  queue_free_full(g->redo_stack, free);

  free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  assert(g != NULL);
  assert(i < g->height);
  assert(j < g->width);
  g->shape[i * g->width + j] = s;
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
  assert(g != NULL);
  assert(i < g->height);
  assert(j < g->width);
  assert(i >= 0);
  assert(j >= 0);
  return g->shape[i * g->width + j];
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  assert(g != NULL);
  assert(i < g->height);
  assert(j < g->width);
  g->direction[i * g->width + j] = o;
}

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  assert(g != NULL);
  assert(i < g->height);
  assert(j < g->width);
  return g->direction[i * g->width + j];
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (i >= g->height || j >= g->width) {
    exit(EXIT_FAILURE);
  }
  if (nb_quarter_turns == 0) {
    exit(EXIT_FAILURE);
  }
  direction dir = game_get_piece_orientation(g, i, j);
  if (nb_quarter_turns > 0) {
    game_set_piece_orientation(g, i, j, (dir + nb_quarter_turns) % NB_DIRS);
  } else {
    game_set_piece_orientation(g, i, j,
                               (dir + nb_quarter_turns + NB_DIRS) % NB_DIRS);
  }
  move *m = malloc(sizeof(struct move_s));
  m->j = j;
  m->i = i;
  m->olds = game_get_piece_shape(g, i, j);
  m->olds_orientation = dir;
  m->news = m->olds;
  m->news_orientation = game_get_piece_orientation(g, i, j);
  queue_push_head(g->undo_stack, m);
}

bool game_won(cgame g) {
  assert(g);
  return (game_is_well_paired(g) && game_is_connected(g));
}

void game_reset_orientation(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
}

void game_shuffle_orientation(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        game_set_piece_orientation(g, i, j, rand() % NB_DIRS);
      }
    }
  }
}
