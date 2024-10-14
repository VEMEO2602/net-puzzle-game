#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "game.h"
#include "game_aux.h"

int dummy() {
    return EXIT_SUCCESS;
}


int main(int argcount, char* argv[])
{
  int test = 0;
  if (argcount == 2) {
    if (strcmp(argv[1], "dummy") == 0) {
      test = dummy();
    }else {
      test = EXIT_FAILURE;
    }
    if (test == EXIT_SUCCESS) {
      return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
  }
}
