#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"

int main(void) {
    game g_def = game_default();
    char c;
    int i,j;
    int check;
    while (!game_won(g_def)){
        game_print(g_def);
        scanf(" %c", &c);
        printf("Enter a letter (h for help):\n");
        
        if (c == 'h') {
            printf("> Action: Help\n");
            printf("Press 'c <i> <j>' to rotate piece clockwise in square \n");
            printf("Press 'a <i> <j>' to rotate piece anti-clockwise in square \n ");
            printf("Press 'r' to restart\n");
            printf("Press 'q' to quit\n");
        }
        else if (c == 'r') {
            game_shuffle_orientation(g_def);
            printf("You have reset the game\n");
        }
        else if (c == 'q') {
            game_delete(g_def);
            printf("You have deleted the game\n");
            return EXIT_SUCCESS;
        }
        else if (c == 'c' ||  c == 'a'){
            check=scanf(" %d %d", &i , &j);
            if (check ==2){
                if (c=='c'){
                game_play_move(g_def,i,j,1);
                }
            else if (c == 'a'){
                game_play_move(g_def,i,j,-1);
                }
            else {
            printf("Invalid move! Press 'h' to see a list of commands.\n");
            continue;
        }
            }
            
        }
        else {
            printf("Invalid move! Press 'h' to see a list of commands.\n");
        }

    }
    printf("Congratulations, you have won!\n");
    game_print(g_def);
    game_delete(g_def);
    return EXIT_SUCCESS;
}