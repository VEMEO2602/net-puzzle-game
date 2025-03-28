#include "model.h"
#include <SDL.h>
#include <SDL_image.h> // required to load transparent texture from PNG
#include <SDL_ttf.h>   // required to use TTF fonts
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"

#define BACKGROUND "misc/background.jpg"
#define S_PIXEL 79
#define EMP "misc/EMP.png"
#define CE "misc/CE.png"
#define CN "misc/CN.png"
#define CS "misc/CS.png"
#define CW "misc/CW.png"
#define EE "misc/EE.png"
#define EN "misc/EN.png"
#define ES "misc/ES.png"
#define EW "misc/EW.png"
#define SE "misc/SE.png"
#define SN "misc/SN.png"
#define SS "misc/SS.png"
#define SW "misc/SW.png"
#define TE "misc/TE.png"
#define TN "misc/TN.png"
#define TS "misc/TS.png"
#define TW "misc/TW.png"

/* **************************************************************** */

struct Env_t {
  SDL_Texture *background;
  game g;
  int col;
  int lign;
  SDL_Texture **grid; // doi thanh array cua pointer grid
};

/* **************************************************************** */

square get_square(game g, int i, int j) {
  square s;
  s.s = game_get_piece_shape(g, i, j);
  s.o = game_get_piece_orientation(g, i, j);
  return s;
}

const char *get_grill_texture(int i, int j, square s) {
  switch (s.s) {
  case EMPTY:
    return EMP;
  case ENDPOINT:
    if (s.o == NORTH)
      return EN;
    else if (s.o == SOUTH)
      return ES;
    else if (s.o == EAST)
      return EE;
    else
      return EW;
  case SEGMENT:
    if (s.o == NORTH)
      return SN;
    else if (s.o == SOUTH)
      return SS;
    else if (s.o == EAST)
      return SE;
    else
      return SW;

  case CORNER:
    if (s.o == NORTH)
      return CN;
    else if (s.o == SOUTH)
      return CS;
    else if (s.o == EAST)
      return CE;
    else
      return CW;
  case TEE:
    if (s.o == NORTH)
      return TN;
    else if (s.o == SOUTH)
      return TS;
    else if (s.o == EAST)
      return TE;
    else
      return TW;
  case CROSS:
    return CE;
  case NB_SHAPES:
    return EMP; // default texture
  default:
    return EMP; // default texture
  }
}

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));
  if (argc == 2) {
    char *filename = argv[1];
    env->g = game_load(filename);
  } else {
    env->g = game_default(); // charge le jeu par défaut si aucun jeu n'est
                             // donné en paramètre
  }

  env->col = game_nb_cols(env->g);
  env->lign = game_nb_rows(env->g);
  int size = env->col * env->lign;

  env->grid = malloc(size * sizeof(SDL_Texture *)); // malloc cho grid array
  if (!env->grid)
    ERROR("malloc: %s\n", "env->grid");

  /* PUT YOUR CODE HERE TO INIT TEXTURES, ... */

  for (int i = 0; i < size; i++) {

    env->grid[i] = IMG_LoadTexture(ren, TW); // initialise gridwith tw
  }

  for (int i = 0; i < env->lign; i++) {
    for (int j = 0; j < env->col; j++) {
      square s = get_square(env->g, i, j);
      env->grid[i * env->col + j] =
          IMG_LoadTexture(ren, get_grill_texture(i, j, s));
      if (!env->grid[i * env->col + j])
        ERROR("IMG_LoadTexture: %s\n", get_grill_texture(i, j, s));
    }
  }

  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background)
    ERROR("IMG_LoadTexture: %s\n", BACKGROUND);
  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */

  /* get current window size */
  SDL_Rect rect;
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  float ratiow = w / ((float)env->col * S_PIXEL + S_PIXEL * 2);
  float ratioh = h / ((float)env->lign * S_PIXEL + S_PIXEL * 2);
  float ratio;
  if (ratiow < ratioh) {
    ratio = ratiow;
  } else {
    ratio = ratioh;
  }

  float size = S_PIXEL * ratio;

  /* render background texture */
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  // traçage de la grille
  SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
  for (int i = 0; i < env->col + 1; i++) {
    SDL_RenderDrawLine(ren, (i * size) + w / 2.0 - (env->col / 2) * size,
                       (h / 2 - env->lign / 2 * size),
                       (i * size + w / 2 - env->col / 2 * size),
                       ((env->lign) * size + h / 2 - env->lign / 2 * size));
  }
  for (int i = 0; i < env->lign + 1; i++) {
    SDL_RenderDrawLine(ren, (w / 2 - env->col / 2 * size),
                       (i * size + h / 2 - env->lign / 2 * size),
                       ((env->col) * size + w / 2 - env->col / 2 * size),
                       (i * size + h / 2 - env->lign / 2 * size));
  }

  for (int i = 0; i < env->lign; i++) { // loop to display the grid
    for (int j = 0; j < env->col; j++) {
      rect.x = j * size + w / 2 - env->col / 2 * size;
      rect.y = i * size + h / 2 - env->lign / 2 * size;
      rect.w = size;
      rect.h = size;
      SDL_RenderCopy(ren, env->grid[i * env->col + j], NULL, &rect);
    }
  }
  /*SDL_QueryTexture(env->grid, NULL, NULL, &rect.w, &rect.h);
  rect.w *= ratio;                       // Scale texture width
  rect.h *= ratio;                       // Scale texture height
  rect.x = w / 2 - env->col / 2 * size;  // Align to grid
  rect.y = h / 2 - env->lign / 2 * size; // Align to grid
  SDL_RenderCopy(ren, env->grid, NULL, &rect);*/
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  /* PUT YOUR CODE HERE TO PROCESS EVENTS */

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  SDL_DestroyTexture(env->background);
  free(env);
}

/* **************************************************************** */
