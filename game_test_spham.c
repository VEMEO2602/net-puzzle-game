#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"


bool dummy(){
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[])
{
  
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0){
    ok = dummy();
  }else{
    fprintf(stderr, "Error: name \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }
}


