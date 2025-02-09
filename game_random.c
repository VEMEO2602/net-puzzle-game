#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int main(int argc, char *argv[]) {

  // For random games everytime
  srand(time(NULL));
  if (argc < 7 || argc > 8) {
    fprintf(stderr, "Usage: ./game_random <nb_rows> <nb_cols> <wrapping> "
                    "<nb_empty> <nb_extra> <shuffle> [<filename>]\n");
    return EXIT_FAILURE;
  }

  uint nb_rows = atoi(argv[1]);
  uint nb_cols = atoi(argv[2]);
  bool wrapping = atoi(argv[3]);
  uint nb_empty = atoi(argv[4]);
  uint nb_extra = atoi(argv[5]);
  bool shuffle = atoi(argv[6]);

  game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
  if (!g) {
    return EXIT_FAILURE;
  }
  if (shuffle) {
    game_shuffle_orientation(g);
  }

  game_print(g);

  if (argc == 8) {
    game_save(g, argv[7]);
  }
  game_delete(g);
  return EXIT_SUCCESS;
}