#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#define N 4

/*static void print_usage(void) {
  fprintf(stderr, "Usage: game_solve <option> <input> [<output>]\n");
  fprintf(stderr, "Options:\n");
  fprintf(stderr, "  -s    Search for a solution and save it to output file\n");
  fprintf(stderr,
          "  -c    Count number of solutions and save it to output file\n");
}

int main(int argc, char *argv[]) {
  // Check minimum number of arguments
  if (argc < 3) {
    print_usage();
    return EXIT_FAILURE;
  }

  // Load game from input file
  game g = game_load(argv[2]);
  if (g == NULL) {
    fprintf(stderr, "Error: Could not load game from file %s\n", argv[2]);
    return EXIT_FAILURE;
  }

  bool tosave = (argc == 4);

  if (strcmp(argv[1], "-s") == 0) {
    if (!game_solve(g)) {
      fprintf(stderr, "Error: No solution exists\n");
      game_delete(g);
      return EXIT_FAILURE;
    }

    if (tosave) {
      game_save(g, argv[3]);
    } else {
      game_print(g);
    }
  } else if (strcmp(argv[1], "-c") == 0) {
    uint solutions = game_nb_solutions(g);

    if (tosave) {
      FILE *out = fopen(argv[3], "w");
      if (out == NULL) {
        fprintf(stderr, "Error: Could not open output file %s\n", argv[3]);
        game_delete(g);
        return EXIT_FAILURE;
      }
      fprintf(out, "%u\n", solutions);
      fclose(out);
    } else {
      printf("%u\n", solutions);
    }
  }
  // Invalid option
  else {
    fprintf(stderr, "Error: Invalid option %s\n", argv[1]);
    print_usage();
    game_delete(g);
    return EXIT_FAILURE;
  }

  game_delete(g);
  return EXIT_SUCCESS;
}*/

// main don gian test phuong trinh, xong roi ghep vao cai tren kia
int main(int argc, char *argv[]) {
  // Load game from file
  game g = game_load("game11.sol2");
  if (!g) {
    fprintf(stderr, "Error: Could not load game file\n");
    return EXIT_FAILURE;
  }

  // Print initial game state
  printf("Initial game state:\n");
  game_print(g);
  printf("\n");

  // Try to solve the game
  bool solved = game_solve(g);
  if (solved) {
    printf("\nSolution found:\n");
    game_print(g);
  } else {
    printf("\nNo solution found!\n");
  }

  uint nb_solve = game_nb_solutions(g);
  printf("Number of solutions: %u\n", nb_solve);

  game_delete(g);
  return solved ? EXIT_SUCCESS : EXIT_FAILURE;
}