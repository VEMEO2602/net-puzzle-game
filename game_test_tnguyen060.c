#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#include "game.h"
#include "game_aux.h"

int test_dummy() {
    return EXIT_SUCCESS;
}

int test_game_play_move(){
    game g = game_default();
    

    assert(i < DEFAULT_SIZE);
    assert(j < DEFAULT_SIZE);
    for (int t = 0)

}



int test_game_won(){
  game sol = game_default_solution();
  bool test1 = game_won(sol);
  game g = game_default();
  bool test2 = !game_won(g);
  game_delete(sol);
  game_delete(g);
  if(test1 && test2){
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
  
}

int test_game_print(void){
    game g = game_default();
    game_print(g);
    if(g == NULL){
        game_delete(g);
        return EXIT_FAILURE;
    }
    game_delete(g);
    return EXIT_SUCCESS;
}







int main(int argcount, char* argv[]) {
    int test = EXIT_FAILURE;

    if (argcount == 2) {
        if (strcmp(argv[1], "dummy") == 0) {
            test = test_dummy();
        }
    }

    return test;
}

