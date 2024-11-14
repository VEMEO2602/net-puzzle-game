#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include <stdbool.h>

#include "game.h"


struct game_s {
  uint size;
  shape* shape;
  direction* direction;
};
typedef struct game_s* game;

#endif  // __GAME_STRUCT_H__