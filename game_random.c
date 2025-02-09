#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc != 6) {
    fprintf(stderr, "invalid argument ");
    return EXIT_FAILURE;
  } else {
    game g =
        game_random(atoi(argv[1]), atoi(argv[2]), (strcmp(argv[3], "1") == 0),
                    atoi(argv[4]), atoi(argv[5]));
    game_print(g);
    game_delete(g);
  }
  return EXIT_SUCCESS;
}