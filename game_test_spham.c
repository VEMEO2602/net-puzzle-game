#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"


bool test_dummy(){
    return EXIT_SUCCESS;
}
int test_game_new_empty(){
  game g = game_new_empty();
  for (int i=0; i < DEFAULT_SIZE; i++ ){
    for (int j=0; j < DEFAULT_SIZE; j++ ){
      shape shap = game_get_piece_shape(g,i,j);
      direction dir = game_get_piece_orientation(g,i,j);
      if(shap != EMPTY ||dir != NORTH){
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }
  game_delete(g);
  return EXIT_SUCCESS;
  
  
}


int test_game_new() {
  int n = DEFAULT_SIZE * DEFAULT_SIZE;
  shape shap[n];
  direction dir[n];
  for(int i = 0; i < n;i++){
    dir[i] = NORTH;
    shap[i] = EMPTY;
  }
  game g1 = game_new(shap, dir);
  game g2 = game_new_empty();
  if (game_equal(g1, g2,true)) {
    game_delete(g1);
    game_delete(g2);
    return EXIT_SUCCESS;
  }
  game_delete(g1);
  game_delete(g2);
  return EXIT_FAILURE;
}

int test_game_copy(){
  game g = game_default();
  game p = game_copy(g);
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++){
          if(game_get_piece_orientation(g, i, j) != game_get_piece_orientation(p, i, j)){
            game_delete(g);
            game_delete(p);
            return EXIT_FAILURE;
          }
          if(game_get_piece_shape(g, i, j) != game_get_piece_shape(p, i, j)){
            game_delete(g);
            game_delete(p);
            return EXIT_FAILURE;
          }
        }
  } 
  return EXIT_SUCCESS;  
} 

int test_game_equal(){
  game g1 = game_default();
  game g2 = game_default();
  game g3 = game_new_empty();
  if (game_equal(g1,g2,true) == false || game_equal(g1,g2,true)==true){
    game_delete(g1);
    game_delete(g2);
    game_delete(g3);
    return EXIT_FAILURE
  }
  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  return EXIT_SUCCESS;


  /*bool equal = true;

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g1, i, j) != game_get_piece_shape(g2, i, j) || game_get_piece_orientation(g1, i, j) != game_get_piece_orientation(g2, i, j)) {
        equal = false;
        break;
      }
    }
    if (!equal) break;
  }

  if (!equal || !game_equal(g1, g2, true)) {
    game_delete(g1);
    game_delete(g2);
    return EXIT_FAILURE;
  }

  game_delete(g1);
  game_delete(g2);
  return EXIT_SUCCESS;*/
}

int test_game_delete(){
  game g = game_default();
  game_delete(g);
  if(g == NULL){
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

int test_game_set_piece_shape(){
  game g = game_default();
  game_set_piece_shape(g,0,0,CORNER);
  game_set_piece_shape(g,0,1,TEE);
  shape shap1 = game_get_piece_shape(g,0,0);
  shape shap2 = game_get_piece_shape(g,0,1);
  if (shap1 == CORNER && shap2 == TEE){
    game_delete(g);
    return EXIT_SUCCESS;
  }
  game_delete(g);    
  return EXIT_FAILURE;
}

int test_game_set_piece_orientation(){
  game g = game_default();
  game_set_piece_orientation(g,0,0,SOUTH);
  game_set_piece_orientation(g,0,1,NORTH);
  direction dir1 = game_get_piece_orientation(g,0,0);
  direction dir2 = game_get_piece_orientation(g,0,1);
  if (dir1 == SOUTH && dir2 == NORTH){
    game_delete(g);
    return EXIT_SUCCESS;
  }
  game_delete(g);    
  return EXIT_FAILURE;
}





int main(int argcount, char* argv[]) {
    int test;
    if (argcount == 2) {
        if (strcmp(argv[1], "dummy") == 0) {
            test = test_dummy();
        } else if (strcmp(argv[1], "game_new_empty") == 0) {
            test = test_game_new_empty();
        } else if (strcmp(argv[1], "game_new") == 0) {
            test = test_game_new();
        } else if (strcmp(argv[1], "game_copy") == 0) {
            test = test_game_copy();
        } else if (strcmp(argv[1], "game_equal") == 0) {
            test = test_game_equal();
        } else if (strcmp(argv[1], "game_delete") == 0) {
            test = test_game_delete();
        } else if (strcmp(argv[1], "game_set_piece_shape") == 0) {
            test = test_game_set_piece_shape();
        } else if (strcmp(argv[1], "game_set_piece_orientation") == 0) {
            test = test_game_set_piece_orientation();
        }
        else{
            test = EXIT_FAILURE;
        }
    }
    if(test == EXIT_SUCCESS){
      return test;
    }
    return EXIT_FAILURE;
}







