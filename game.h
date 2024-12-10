#ifndef __GAME_H__
#define __GAME_H__
 
#include <stdbool.h>
 
typedef unsigned int uint;
 
#define DEFAULT_SIZE 5
 
typedef enum {
  EMPTY = 0, 
  ENDPOINT,  
  SEGMENT,   
  CORNER,    
  TEE,       
  CROSS,     
  NB_SHAPES  
} shape;
 
typedef enum {
  NORTH = 0, 
  EAST,      
  SOUTH,     
  WEST,      
  NB_DIRS    
} direction;
 
typedef struct game_s* game;
 
typedef const struct game_s* cgame;
 
game game_new_empty(void);
 
game game_new(shape* shapes, direction* orientations);
 
game game_copy(cgame g);
 
bool game_equal(cgame g1, cgame g2, bool ignore_orientation);
 
void game_delete(game g);
 
void game_set_piece_shape(game g, uint i, uint j, shape s);
 
void game_set_piece_orientation(game g, uint i, uint j, direction o);
 
shape game_get_piece_shape(cgame g, uint i, uint j);
 
direction game_get_piece_orientation(cgame g, uint i, uint j);
 
void game_play_move(game g, uint i, uint j, int nb_quarter_turns);
 
bool game_won(cgame g);
 
void game_reset_orientation(game g);
 
void game_shuffle_orientation(game g);
 
#endif  // __GAME_H__