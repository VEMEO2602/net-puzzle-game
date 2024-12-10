#ifndef __GAME_PRIVATE_H__
#define __GAME_PRIVATE_H__

#include <stdbool.h>

#include "game.h"
#include "queue.h"



struct move_s {
    uint i, j;
    shape olds, news;
    direction olds_orientation, news_orientation;
};

typedef struct move_s move;





/** push a move in the stack */
void _stack_push_move(queue* q, move m);

/** pop a move from the stack */
move _stack_pop_move(queue* q);

/** test if the stack is empty */
bool _stack_is_empty(queue* q);

/** clear all the stack */
void _stack_clear(queue* q);

#endif  // __GAME_PRIVATE_H__