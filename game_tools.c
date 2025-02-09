#include "game_tools.h"
#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// @copyright University of Bordeaux. All rights reserved, 2024.

/* ************************************************************************** */

/** @brief Hard-coding of pieces (shape & orientation) in an integer array.
 * @details The 4 least significant bits encode the presence of an half-edge in
 * the N-E-S-W directions (in that order). Thus, binary coding 1100 represents
 * the piece "└" (a corner in north orientation).
 */
static uint _code[NB_SHAPES][NB_DIRS] = {
    {0b0000, 0b0000, 0b0000, 0b0000}, // EMPTY {" ", " ", " ", " "}
    {0b1000, 0b0100, 0b0010, 0b0001}, // ENDPOINT {"^", ">", "v", "<"},
    {0b1010, 0b0101, 0b1010, 0b0101}, // SEGMENT {"|", "-", "|", "-"},
    {0b1100, 0b0110, 0b0011, 0b1001}, // CORNER {"└", "┌", "┐", "┘"}
    {0b1101, 0b1110, 0b0111, 0b1011}, // TEE {"┴", "├", "┬", "┤"}
    {0b1111, 0b1111, 0b1111, 0b1111}  // CROSS {"+", "+", "+", "+"}
};

/* ************************************************************************** */

/** encode a shape and an orientation into an integer code */
static uint _encode_shape(shape s, direction o) { return _code[s][o]; }

/* ************************************************************************** */

/** decode an integer code into a shape and an orientation */
static bool _decode_shape(uint code, shape *s, direction *o) {
  assert(code >= 0 && code < 16);
  assert(s);
  assert(o);
  for (int i = 0; i < NB_SHAPES; i++)
    for (int j = 0; j < NB_DIRS; j++)
      if (code == _code[i][j]) {
        *s = i;
        *o = j;
        return true;
      }
  return false;
}

/* ************************************************************************** */

/** add an half-edge in the direction d */
static void _add_half_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  shape s = game_get_piece_shape(g, i, j);
  direction o = game_get_piece_orientation(g, i, j);
  uint code = _encode_shape(s, o);
  uint mask = 0b1000 >> d;    // mask with half-edge in the direction d
  assert((code & mask) == 0); // check there is no half-edge in the direction d
  uint newcode = code | mask; // add the half-edge in the direction d
  shape news;
  direction newo;
  bool ok = _decode_shape(newcode, &news, &newo);
  assert(ok);
  game_set_piece_shape(g, i, j, news);
  game_set_piece_orientation(g, i, j, newo);
}

/* ************************************************************************** */

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

/* ************************************************************************** */

/**
 * @brief Add an edge between two adjacent squares.
 * @details This is done by modifying the pieces of the two adjacent squares.
 * More precisely, we add an half-edge to each adjacent square, so as to build
 * an edge between these two squares.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction of the adjacent square
 * @pre @p g must be a valid pointer toward a game structure.
 * @pre @p i < game height
 * @pre @p j < game width
 * @return true if an edge can be added, false otherwise
 */
static bool _add_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  uint nexti, nextj;
  bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
  if (!next)
    return false;

  // check if the two half-edges are free
  bool he = game_has_half_edge(g, i, j, d);
  if (he)
    return false;
  bool next_he = game_has_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));
  if (next_he)
    return false;

  _add_half_edge(g, i, j, d);
  _add_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));

  return true;
}

/* ************************************************************************** */

// game game_load(char *filename) {
//   FILE *file;
//   int ch;
//   uint nb_rows;
//   uint nb_cols;
//   bool wrapping;
//   char to_char;
//   int i = 0;
//   int j = 0;
//   int nb_count = 0;

//   file =
//       fopen(filename,
//             "r"); // open file, the pointer is already at the head of the
//             file
//   if (file == NULL) {
//     fprintf(stderr, "Unable to open file\n");
//     exit(EXIT_FAILURE);
//   }

//   fscanf(file, "%u %u %d %u", &nb_rows, &nb_cols, (int *)&wrapping);

//   game g = game_new_empty_ext(nb_rows, nb_cols,
//                               (bool)wrapping); // Convert int to bool
//   assert(g);
//   shape s = EMPTY;

//   if (g == NULL) {
//     fprintf(stderr, "Unable to create game! \n");
//     exit(EXIT_FAILURE);
//   }
//   while ((ch = fgetc(file)) && ch != EOF) {
//     to_char = (char)ch; // convert ch(int type) to char type
//     if ((ch >= 48 && ch <= 57) || ch == 45) { // condition using ascii table
//       game_set_constraint(g, i, j, to_char);
//     } else if (to_char == 'E') { // set color
//       game_set_piece_shape(g, i, j, SE);
//     } else if (to_char == 'N') {
//       game_set_piece_shape(g, i, j, SN);
//     } else if (to_char == 'S') {
//       game_set_piece_shape(g, i, j, SS);
//     } else if (to_char == 'C') {
//       game_set_piece_shape(g, i, j, SC);
//     } else if (to_char == 'T') {
//       game_set_piece_shape(g, i, j, ST);
//     } else if (to_char == 'X') {
//       game_set_piece_shape(g, i, j, SX);
//     }
//     nb_count = nb_count + 1; // read each element of the file for each 2
//                              // elements read, i implemented by 1
//     if (nb_count % 2 == 0) {
//       i = i + 1;
//       if (s == '\n') {
//         j = j + 1;
//         i = 0;
//       }
//     }
//   }
//   fclose(file);
//   return g;
// }

// another ver
// game game_load(char* filename){
//     if(filename==NULL){
//         fprintf(stderr,"failed");
//         return NULL;
//     }
//     FILE* f=fopen(filename, "r");
//     if(f==NULL){
//         fprintf(stderr,"failed");
//         return NULL;
//     }

//     char shape;
//     char dir;
//     int nb_rows;
//     int nb_cols;
//     bool wrapping;
//     int i=0;
//     int j=0;

//     // if(!fscanf(f,"%d %d %d",&nb_rows, &nb_cols, &wrapping)){
//     //     fprintf(stderr,"failed...");
//     //     return NULL;
//     // }

//     game g=game_new_empty_ext(nb_rows,nb_cols,wrapping);

//     while(fscanf(f,"%c %c", &shape,&dir)==1){
//         if(i<0 || i>=nb_rows||j<0 || j>=nb_cols){
//             return NULL;
//         }
//         switch (shape) {
//             case 'E':
//                 game_set_piece_shape(g,i,j,EMPTY);
//                 break;
//             case 'N':
//                 game_set_piece_shape(g,i,j,ENDPOINT);
//                 break;
//             case 'S':
//                 game_set_piece_shape(g,i,j,SEGMENT);
//                 break;
//             case 'C':
//                 game_set_piece_shape(g,i,j,CORNER);
//                 break;
//             case 'T':
//                 game_set_piece_shape(g,i,j,TEE);
//                 break;
//             case 'X':
//                 game_set_piece_shape(g,i,j,CROSS);
//                 break;
//             default:
//                 break;
//                 }

//         switch (dir) {
//             case 'N':
//                 game_set_piece_orientation(g,i,j,NORTH);
//                 break;
//             case 'E':
//                 game_set_piece_orientation(g,i,j,EAST);
//                 break;
//             case 'S':
//                 game_set_piece_orientation(g,i,j,SOUTH);
//                 break;
//             case 'W':
//                 game_set_piece_orientation(g,i,j,WEST);
//                 break;
//             default:
//                 break;
//                 }

//         if(j==nb_cols-1){
//             j=0;
//             i++;
//         }else{j++;}

//            }
//         return g;

// }
game game_load(char *filename) {
  if (filename == NULL) {
    fprintf(stderr, "failed...\n");
    return NULL;
  }

  FILE *f = fopen(filename, "r");
  if (f == NULL) {
    fprintf(stderr, "failed...\n");
    return NULL;
  }

  uint nb_rows, nb_cols;
  int wrapping;
  if (fscanf(f, "%u %u %d\n", &nb_rows, &nb_cols, &wrapping) != 3) {
    fprintf(stderr, "failed...\n");
    fclose(f);
    return NULL;
  }

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g == NULL) {
    fclose(f);
    return NULL;
  }

  char shape, dir;
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      fscanf(f, " %c%c", &shape, &dir);

      switch (shape) {
      case 'E':
        game_set_piece_shape(g, i, j, EMPTY);
        break;
      case 'N':
        game_set_piece_shape(g, i, j, ENDPOINT);
        break;
      case 'S':
        game_set_piece_shape(g, i, j, SEGMENT);
        break;
      case 'C':
        game_set_piece_shape(g, i, j, CORNER);
        break;
      case 'T':
        game_set_piece_shape(g, i, j, TEE);
        break;
      case 'X':
        game_set_piece_shape(g, i, j, CROSS);
        break;
      }

      switch (dir) {
      case 'N':
        game_set_piece_orientation(g, i, j, NORTH);
        break;
      case 'E':
        game_set_piece_orientation(g, i, j, EAST);
        break;
      case 'S':
        game_set_piece_orientation(g, i, j, SOUTH);
        break;
      case 'W':
        game_set_piece_orientation(g, i, j, WEST);
        break;
      }
    }
  }

  fclose(f);
  return g;
}

void game_save(cgame g, char *filename) {
  FILE *file = fopen(filename, "w");
  if (file == NULL) {
    fprintf(stderr, "Failed to open file for writing\n");
    exit(EXIT_FAILURE);
  }

  fprintf(file, "%u %u %d\n", g->nb_rows, g->nb_cols, g->wrapping);

  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {

      char shape = ' ';
      switch (game_get_piece_shape(g, i, j)) {
      case EMPTY:
        shape = 'E';
        break;
      case ENDPOINT:
        shape = 'N';
        break;
      case SEGMENT:
        shape = 'S';
        break;
      case CORNER:
        shape = 'C';
        break;
      case TEE:
        shape = 'T';
        break;
      case CROSS:
        shape = 'X';
        break;
      default:
        break;
      }

      char direction = ' ';
      switch (game_get_piece_orientation(g, i, j)) {
      case NORTH:
        direction = 'N';
        break;
      case EAST:
        direction = 'E';
        break;
      case SOUTH:
        direction = 'S';
        break;
      case WEST:
        direction = 'W';
        break;
      default:
        break;
      }

      fprintf(file, "%c%c ", shape, direction);
    }
    fprintf(file, "\n");
  }

  fclose(file);
}

void get_random_non_null_cell(game g, uint *row, uint *col, uint nb_rows,
                              uint nb_cols) {
  do {

    *row = (((double)rand() * nb_rows) / RAND_MAX);
    *col = (((double)rand() * nb_cols) / RAND_MAX);
  } while (game_get_piece_shape(g, *row, *col) ==
           EMPTY); // Repeat if the cell is empty
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (!g)
    return NULL;

  uint start_i = rand() % nb_rows;
  uint start_j = rand() % nb_cols;
  uint d = (((double)rand() * NB_DIRS) / RAND_MAX);
  uint pi_next, pj_next;

  if (game_get_ajacent_square(g, start_i, start_j, d, &pi_next, &pj_next)) {
    game_set_piece_shape(g, start_i, start_j, ENDPOINT);
    game_set_piece_orientation(g, start_i, start_j, d);
    game_set_piece_shape(g, pi_next, pj_next, ENDPOINT);
    game_set_piece_orientation(g, pi_next, pj_next, (d + 2) % NB_DIRS);
  }

  // Add remaining pieces
  uint pieces_added = 2;
  while (pieces_added < nb_rows * nb_cols - nb_empty) {
    uint row, col;
    get_random_non_null_cell(g, &row, &col, nb_rows, nb_cols);
    d = rand() % NB_DIRS;

    if (game_get_ajacent_square(g, row, col, d, &pi_next, &pj_next)) {
      if (game_get_piece_shape(g, pi_next, pj_next) != EMPTY) {
        continue;
      }
      bool ok = _add_edge(g, row, col, d);
      if (ok) {
        game_set_piece_shape(g, pi_next, pj_next, ENDPOINT);
        game_set_piece_orientation(g, pi_next, pj_next, (d + 2) % NB_DIRS);
        pieces_added++;
      }
    }
  }

  // Add cycles
  for (uint i = 0; i < nb_extra; i++) {
    uint row, col;
    get_random_non_null_cell(g, &row, &col, nb_rows, nb_cols);
    d = rand() % NB_DIRS;

    if (game_get_ajacent_square(g, row, col, d, &pi_next, &pj_next)) {
      if (game_get_piece_shape(g, pi_next, pj_next) == EMPTY) {
        continue;
      }
      bool ok = _add_edge(g, row, col, d);
      if (ok)
        i++;
    }
  }

  return g;
}