#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "game_private.h"
#include "queue.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

game game_new_empty(void) {
  game g = (struct game_s *)malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "failed to allocate\n");
    return NULL;
  }
  g->height = DEFAULT_SIZE;
  g->width = DEFAULT_SIZE;
  g->shape = (shape *)calloc(g->height * g->width, sizeof(shape));
  if (g->shape == NULL) {
    free(g);
    fprintf(stderr, "failed to allocate\n");
    return NULL;
  }

  g->direction = (direction *)calloc(g->height * g->width, sizeof(direction));
  if (g->direction == NULL) {
    free(g->shape);
    free(g);
    fprintf(stderr, "failed to allocate\n");
    return NULL;
  }

  // Initialize all shapes to EMPTY and directions to NORTH
  for (int i = 0; i < g->height * g->width; i++) {
    g->shape[i] = EMPTY;
    g->direction[i] = NORTH;
  }

  return g;
}

game game_new(shape *shapes, direction *orientation) {
  if (shapes == NULL || orientation == NULL) {
    fprintf(stderr, "wrong parameter\n");
    return NULL;
  }

  game g = game_new_empty();
  if (g == NULL) {
    return NULL;
  }

  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      g->shape[i * g->width + j] = shapes[i * g->width + j];
      g->direction[i * g->width + j] = orientation[i * g->width + j];
    }
  }

  return g;
}

game game_copy(cgame g) {
  assert(g);
  game g_copy = game_new_empty();
  assert(g_copy);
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
  if (g1->height != g2->height || g1->width != g2->width) {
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
  queue_free(g->undo_stack);
  queue_free(g->redo_stack);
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
 //them move vua choi vao queue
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

  move* info= malloc(sizeof(struct move_s));
  if(info==NULL){
    exit(EXIT_FAILURE);
  }

  direction dir = game_get_piece_orientation(g, i, j);
  info->i=i;
  info->j=j;
  info->olds_orientation=dir;

  if (nb_quarter_turns > 0) {
    game_set_piece_orientation(g, i, j, (dir + nb_quarter_turns) % NB_DIRS);
    info->news_orientation=(dir + nb_quarter_turns) % NB_DIRS;
  } else {
    game_set_piece_orientation(g, i, j, (dir + nb_quarter_turns + NB_DIRS) % NB_DIRS);
    info->news_orientation=(dir + nb_quarter_turns + NB_DIRS) % NB_DIRS;
  }
  queue_push_head(g->undo_stack,info);

}

bool game_won(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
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
