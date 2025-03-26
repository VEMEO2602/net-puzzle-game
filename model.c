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
#include "game_tools.h"

#define BACKGROUND "misc/background.jpg"
#define S_PIXEL 50

/* **************************************************************** */

struct Env_t {
  SDL_Texture *background;
  game g;
  int col;
  int lign;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));
  if (argc == 2) {
    char* filename = argv[1];
    env->g = game_load(filename);
  } else {
    env->g = game_default();  // charge le jeu par défaut si aucun jeu n'est donné en paramètre
  }
  env->col = game_nb_cols(env->g);
  env->lign = game_nb_rows(env->g);

  /* PUT YOUR CODE HERE TO INIT TEXTURES, ... */

  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background)
    ERROR("IMG_LoadTexture: %s\n", BACKGROUND);
  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */

  /* get current window size */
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
SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);  for (int i = 0; i < env->col + 1; i++) {
    SDL_RenderDrawLine(ren, (i * size) + w / 2.0 - (env->col / 2) * size, (h / 2 - env->lign / 2 * size),
                       (i * size + w / 2 - env->col / 2 * size), ((env->lign) * size + h / 2 - env->lign / 2 * size));
  }
  for (int i = 0; i < env->lign + 1; i++) {
    SDL_RenderDrawLine(ren, (w / 2 - env->col / 2 * size), (i * size + h / 2 - env->lign / 2 * size),
                       ((env->col) * size + w / 2 - env->col / 2 * size), (i * size + h / 2 - env->lign / 2 * size));
  }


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
