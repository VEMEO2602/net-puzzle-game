#include "game_private.h"

#include "queue.h"
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

bool _stack_is_empty(queue *stack) { return queue_is_empty(stack); }

move _stack_pop_move(queue *stack) {
  move *m = queue_pop_head(stack);
  move result = *m;
  free(m);
  return result;
}

void _stack_push_move(queue *stack, move m) {
  move *new_move = (move *)malloc(sizeof(move));
  *new_move = m;
  queue_push_head(stack, new_move);
}

void _stack_clear(queue *q) {
  assert(q);
  queue_clear_full(q, free);
  assert(queue_is_empty(q));
}
