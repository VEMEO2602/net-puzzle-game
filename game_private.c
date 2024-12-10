#include "game_private.h"

#include "queue.h"
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

/* ************************************************************************** */
/*                             STACK ROUTINES                                 */
/* ************************************************************************** */

void _stack_push_move(queue *q, move m) {
  assert(q);
  move *pm = malloc(sizeof(move));
  assert(pm);
  *pm = m;
  queue_push_head(q, pm);
}

/* ************************************************************************** */

move _stack_pop_move(queue *q) {
  assert(q);
  move *pm = queue_pop_head(q);
  assert(pm);
  move m = *pm;
  free(pm);
  return m;
}

/* ************************************************************************** */

bool _stack_is_empty(queue *q) {
  assert(q);
  return queue_is_empty(q);
}

/* ************************************************************************** */

void _stack_clear(queue *q) {
  assert(q);
  queue_clear_full(q, free);
  assert(queue_is_empty(q));
}
