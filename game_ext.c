#include "game_ext.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_private.h"
#include "game_struct.h"
#include "queue.h"

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  assert(g);

  // Set squares
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      if (shapes != NULL) {
        game_set_piece_shape(g, i, j, shapes[i * nb_cols + j]);
        game_set_piece_orientation(g, i, j, orientations[i * nb_cols + j]);
      }
    }
  }

  return g;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  game g = (game)malloc(sizeof(struct game_s));
  assert(g);
  g->height = nb_rows;
  g->width = nb_cols;
  g->wrapping = wrapping;
  g->shape = (shape *)calloc(g->height * g->width, sizeof(shape));
  if (g->shape == NULL) {
    free(g);
    return NULL;
  }
  g->direction = (direction *)calloc(g->height * g->width, sizeof(direction));
  if (g->direction == NULL) {
    free(g->shape);
    free(g);
    return NULL;
  }

  // Initialize all shapes to EMPTY and directions to NORTH
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      game_set_piece_shape(g, i, j, EMPTY);
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }

  // Initialize history
  g->undo_stack = queue_new();
  if (g->undo_stack == NULL) {
    free(g->shape);
    free(g->direction);
    free(g);
    return NULL;
  }
  g->redo_stack = queue_new();
  if (g->redo_stack == NULL) {
    queue_free(g->undo_stack);
    free(g->shape);
    free(g->direction);
    free(g);
    return NULL;
  }

  return g;
}

uint game_nb_rows(cgame g) { return g->height; }
uint game_nb_cols(cgame g) { return g->width; }
bool game_is_wrapping(cgame g) { return g->wrapping; }

/*void game_undo(game g) {
  assert(g);
  if (_stack_is_empty(g->undo_stack))
    return;
  move m = _stack_pop_move(g->undo_stack);
  game_set_piece_shape(g, m.i, m.j, m.olds);
  game_set_piece_orientation(g, m.i, m.j, m.olds_orientation);
  _stack_push_move(g->redo_stack, m);
}*/

//cai nay chac phai them queue_push_head vao cai game_play_move thi moi chay dc
void game_undo(game g){
  assert(g);
  if(queue_is_empty(g->undo_stack)){
    return;
  }
  move * info_head=(move *)queue_pop_head(g->undo_stack); 
  game_set_piece_orientation(g,info_head->i,info_head->j,info_head->olds_orientation);
  queue_push_head(g->redo_stack, info_head);
  free(info_head);
}

/*void game_redo(game g) {
  assert(g);
  if (_stack_is_empty(g->redo_stack))
    return;
  move m = _stack_pop_move(g->redo_stack);
  game_set_piece_shape(g, m.i, m.j, m.news);
  game_set_piece_orientation(g, m.i, m.j, m.news_orientation);
  _stack_push_move(g->undo_stack, m);
}*/

void game_redo(game g){
  assert(g);
  if(queue_is_empty(g->redo_stack)){
    return;
  }
  move* info_head=(move *)queue_pop_head(g->redo_stack);
  game_set_piece_orientation(g,info_head->i,info_head->j,info_head->news_orientation);
  queue_push_head(g->undo_stack,info_head);
  free(info_head);
}

