#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[]) {
  game g_def;

  if (argc == 2) {
    g_def = game_load(argv[1]);
    if (g_def == NULL) {
      fprintf(stderr, "Error");
      return EXIT_FAILURE;
    }
  } else {
    g_def = game_default();
  }
  char c;
  int i, j;
  int check;

  while (!game_won(g_def)) {
    game_print(g_def);
    printf("Enter a letter (h for help):\n");
    scanf(" %c", &c);

    if (c == 'h') {
      printf("> Action: Help\n");
      printf("Press 'c <i> <j>' to rotate piece clockwise in square \n");
      printf("Press 'a <i> <j>' to rotate piece anti-clockwise in square \n");
      printf("Press 'r' to restart\n");
      printf("Press 'q' to quit\n");
      printf("Press 'z' to undo\n");
      printf("Press 'y' to redo\n");
      printf("Press 's <filename>' to save game\n");

    } else if (c == 's') {
      char filename[256];
      scanf("%s", filename);
      game_save(g_def, filename);
      printf("Game saved .\n");
    } else if (c == 'r') {
      game_shuffle_orientation(g_def);
      printf("You have reset the game\n");
    } else if (c == 'q') {
      game_delete(g_def);
      printf("You have deleted the game\n");
      return EXIT_SUCCESS;
    } else if (c == 'z') {
      game_undo(g_def);
      printf("Undo last move\n");
    } else if (c == 'y') {
      game_redo(g_def);
      printf("Redo last move\n");
    } else if (c == 'c' || c == 'a') {
      check = scanf(" %d %d", &i, &j);
      if (check == 2) {
        if (c == 'c') {
          game_play_move(g_def, i, j, 1); // Rotate clockwise
        } else if (c == 'a') {
          game_play_move(g_def, i, j, -1); // Rotate anti-clockwise
        }
      } else {
        printf("Invalid input. Please enter the coordinates.\n");
      }
    } else {
      printf("Invalid command. Press 'h' for help.\n");
    }
  }

  game_delete(g_def);
  printf("Congratulations! You have won the game.\n");
  return EXIT_SUCCESS;
}
