#include "game_tools.h"
#include "game_aux.h"
#include "game_struct.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

game game_load(char *filename) {
  FILE *file;
  int ch;
  uint nb_rows;
  uint nb_cols;
  bool wrapping;
  char to_char;
  int i = 0;
  int j = 0;
  int nb_count = 0;

  file =
      fopen(filename,
            "r"); // open file, the pointer is already at the head of the file
  if (file == NULL) {
    fprintf(stderr, "Unable to open file\n");
    exit(EXIT_FAILURE);
  }

  fscanf(file, "%u %u %d %u", &nb_rows, &nb_cols, (int *)&wrapping);

  game g = game_new_empty_ext(nb_rows, nb_cols,
                              (bool)wrapping); // Convert int to bool
  assert(g);
  shape s = EMPTY;

  if (g == NULL) {
    fprintf(stderr, "Unable to create game! \n");
    exit(EXIT_FAILURE);
  }
  while ((ch = fgetc(file)) && ch != EOF) {
    to_char = (char)ch; // convert ch(int type) to char type
    if ((ch >= 48 && ch <= 57) || ch == 45) { // condition using ascii table
      game_set_constraint(g, i, j, to_char);
    } else if (to_char == 'E') { // set color
      game_set_piece_shape(g, i, j, SE);
    } else if (to_char == 'N') {
      game_set_piece_shape(g, i, j, SN);
    } else if (to_char == 'S') {
      game_set_piece_shape(g, i, j, SS);
    } else if (to_char == 'C') {
      game_set_piece_shape(g, i, j, SC);
    } else if (to_char == 'T') {
      game_set_piece_shape(g, i, j, ST);
    } else if (to_char == 'X') {
      game_set_piece_shape(g, i, j, SX);
    }
    nb_count = nb_count + 1; // read each element of the file for each 2
                             // elements read, i implemented by 1
    if (nb_count % 2 == 0) {
      i = i + 1;
      if (s == '\n') {
        j = j + 1;
        i = 0;
      }
    }
  }
  fclose(file);
  return g;
}

// another ver
/*game game_load(char* filename){
    if(filename==NULL){
        fprinf(stderr,"failed");
        return NULL;
    }
    FILE* f=fopen(filename);
    if(f==NULL){
        fprinf(stderr,"failed");
        return NULL;
    }

    char shape;
    char dir;
    int nb_rows;
    int nb_cols;
    bool wrapping;
    int i=0;
    int j=0;

    if(!fscanf(f,"%d %d %d",&nb_rows, &nb_cols, &wrapping)){
        fprintf(stderr,"failed...");
        return NULL;
    }

    game g=game_new_empty_ext(nb_rows,nb_cols,wrapping);

    while(fscanf(f,"%c %c", &shape,&dir)==1){
        if(i<O || i>=nb_rows||j<O || j>=nb_cols){
            return NULL;
        }
        switch (shape) {
            case 'E':
                game_set_piece_shape(g,i,j,EMPTY);
                break;
            case 'N':
                game_set_piece_shape(g,i,j,ENDPOINT);
                break;
            case 'S':
                game_set_piece_shape(g,i,j,SEGMENT);
                break;
            case 'C':
                game_set_piece_shape(g,i,j,CORNER);
                break;
            case 'T':
                game_set_piece_shape(g,i,j,TEE);
                break;
            case 'X':
                game_set_piece_shape(g,i,j,CROSS);
                break;
            default:
                break;
                }

        switch (dir) {
            case 'N':
                game_set_piece_orientation(g,i,j,NORTH);
                break;
            case 'E':
                game_set_piece_orientation(g,i,j,EAST);
                break;
            case 'S':
                game_set_piece_orientation(g,i,j,SOUTH);
                break;
            case 'W':
                game_set_piece_orientation(g,i,j,WEST);
                break;
            default:
                break;
                }

        if(j==nb_cols-1){
            j=0;
            i++;
        }else{j++;}

           }
        return g;




}*/

void game_save(cgame g, char *filename) {
  FILE *file = fopen(filename, "w");
  if (file == NULL) {
    fprintf(stderr, "failed to write into file.");
    exit(EXIT_FAILURE);
  }
  fprintf(file, "%u %u %d %u\n", g->nb_rows, g->nb_cols,
          g->wrapping); // print 1st line
  for (uint i = 0; i < g->nb_rows;
       i++) { // loop to print information about a grid.
    for (uint j = 0; j < g->nb_cols; j++) {
      fprintf(file, "%c%c", game_get_piece_orientation(g, i, j),
              '0' + game_get_piece_shape(g, i, j));
    }
    fprintf(file, "\n");
  }
  fclose(file);
}
