
#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include <stdbool.h>
#include "game.h"
#include "queue.h"
#include "game_ext.h"


struct game_s {
  uint height;
  uint width;
  shape* shape;
  direction* direction;
  queue* undo_stack;   
  queue* redo_stack;
  bool wrapping;

};


#endif  // __GAME_STRUCT_H__
