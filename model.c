#include "model.h"
#include <SDL.h>
#include <SDL_image.h> // required to load transparent texture from PNG
#include <SDL_mixer.h>
#include <SDL_ttf.h> // required to use TTF fonts
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"

#define BACKGROUND "misc/background.jpg"
#define S_PIXEL 79
#define TITLE_FONT "misc/Bruce Forever.ttf"
#define FONT "misc/helvetica.ttf"
#define FONTSIZE 20

#define EMP "misc/EMP.png"
#define CE "misc/CE.png"
#define CN "misc/CN.png"
#define CS "misc/CS.png"
#define CW "misc/CW.png"
#define EE "misc/EE.png"
#define EN "misc/EN.png"
#define ES "misc/ES.png"
#define EW "misc/EW.png"
#define SEA "misc/SE.png" // to not overlay with defined texture in gameh
#define SNO "misc/SN.png"
#define SSO "misc/SS.png"
#define SW "misc/SW.png"
#define TE "misc/TE.png"
#define TN "misc/TN.png"
#define TS "misc/TS.png"
#define TW "misc/TW.png"
#define CR "misc/CR.png"

#define MUSIC_FILE "misc/background_music.mp3" // Change path as needed
#define MUSIC_VOLUME 50

/* **************************************************************** */

struct Env_t {
  SDL_Texture *background;
  game g;
  int col;
  int lign;

  const char *help_text;
  char *save;
  SDL_Texture **grid; // use array of pointers to store shapes
  SDL_Texture *text;
  SDL_Texture *title;
  SDL_Texture *help_title;

  SDL_Texture *won;
};

/* **************************************************************** */
// get the square
square get_square(game g, int i, int j) {
  square s;
  s.s = game_get_piece_shape(g, i, j);
  s.o = game_get_piece_orientation(g, i, j);
  return s;
}

// to filter the texture my friend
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
      return SNO;
    else if (s.o == SOUTH)
      return SSO;
    else if (s.o == EAST)
      return SEA;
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
    return CR;
  case NB_SHAPES:
    return EMP; // default texture
  default:
    return EMP; // default texture
  }
}

//reinitialize the grid array
void reloadAll(SDL_Renderer *ren, Env *env) {
  for (int i = 0; i < env->lign; i++) {
    for (int j = 0; j < env->col; j++) {
      // Free old texture and load new one based on current game state
      SDL_DestroyTexture(env->grid[i * env->col + j]);
      square s = get_square(env->g, i, j);
      env->grid[i * env->col + j] =
          IMG_LoadTexture(ren, get_grill_texture(i, j, s));
      if (!env->grid[i * env->col + j]) {
        ERROR("IMG_LoadTexture: %s\n", get_grill_texture(i, j, s));
      }
    }
  }
}

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));
  if (!env) {
    return NULL;
  }

  env->background = NULL;
  env->g = NULL;
  env->grid = NULL;
  env->text = NULL;
  env->title = NULL;
  env->help_title = NULL;
  env->won = NULL;
  env->save = NULL;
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

  /* implement texture into the map */

  for (int i = 0; i < env->lign; i++) {
    for (int j = 0; j < env->col; j++) {
      square s = get_square(env->g, i, j);
      env->grid[i * env->col + j] =
          IMG_LoadTexture(ren, get_grill_texture(i, j, s));
      if (!env->grid[i * env->col + j])
        ERROR("IMG_LoadTexture: %s\n", get_grill_texture(i, j, s));
    }
  }
  for (int i = 0; i < size; i++) {
    printf("%s\n",
           get_grill_texture(i / env->col, i % env->col,
                             get_square(env->g, i / env->col, i % env->col)));
  }

  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background)
    ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  // initialisation des textes pour les messagebox
  env->help_text =
      "> Click left or right buttons to play move.\n"
      "[n] new random game\n"
      "[r] restart (shuffle)\n"
      "[s] solve but dont click it takes 200 years to solve this game tho\n"
      "[z] undo\n"
      "[y] redo\n"
      "[p] print\n"
      "[h] help\n"
      "[q] quit\n";

  SDL_Color black = {0, 0, 0, 0};
  TTF_Font *font = TTF_OpenFont(FONT, FONTSIZE * 1);
  TTF_Font *title_font = TTF_OpenFont(TITLE_FONT, FONTSIZE * 3);
  if (!font)
    ERROR("TTF_OpenFont: %s\n", FONT);
  SDL_Surface *surf =
      TTF_RenderText_Blended(font, "press [h] to get help :)", black);
  SDL_Surface *surf1 = TTF_RenderText_Blended(title_font, "GG", black);
  SDL_Surface *surf2 = TTF_RenderText_Blended(title_font, "NET", black);
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  env->won = SDL_CreateTextureFromSurface(ren, surf1);
  env->title = SDL_CreateTextureFromSurface(ren, surf2);
  // free
  SDL_FreeSurface(surf);
  SDL_FreeSurface(surf1);
  TTF_CloseFont(font);
  TTF_CloseFont(title_font);
  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {

  /* get current window size */
  SDL_Rect rect;
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  float ratiow = w / ((float)env->col * S_PIXEL + S_PIXEL * 2);
  float ratioh = h / ((float)env->lign * S_PIXEL + S_PIXEL * 2);
  float ratio = (ratiow < ratioh) ? ratiow : ratioh;
  float size = S_PIXEL * ratio;

  /* render background texture */
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.w = rect.w * ratio;
  rect.h = rect.h * ratio;
  rect.x = (w - rect.w) / 2; // Center horizontally
  rect.y = h - rect.h - 10;  // Position at bottom 
  SDL_RenderCopy(ren, env->text, NULL, &rect);

  SDL_QueryTexture(env->title, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - size;
  rect.y = h / 100;
  rect.w = rect.w * ratio;
  rect.h = rect.h * ratio;
  SDL_RenderCopy(ren, env->title, NULL, &rect);

  // traçage de la grille
  // modified to show the grid even when the game is won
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

  if (game_won(env->g)) {
    SDL_QueryTexture(env->won, NULL, NULL, &rect.w, &rect.h);
    rect.w = rect.w * ratio;
    rect.h = rect.h * ratio;
    rect.x = (w - rect.w) / 2; // Center horizontally
    rect.y = (h - rect.h) / 2; // Center vertically
    SDL_RenderCopy(ren, env->won, NULL, &rect);
  }
}

/* **************************************************************** */
// proccess return boolean so i changed all the return values to bool false
// except for quit
bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }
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

  if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);
    int grid_y = (mouse.x - (w / 2 - env->col / 2 * size)) /
                 size; // lay vio tri con tro chuot
    int grid_x = (mouse.y - (h / 2 - env->lign / 2 * size)) /
                 size; // its inverted compare to coordinate of the grid

    if (grid_x >= 0 && grid_x < env->lign && grid_y >= 0 && grid_y < env->col) {
      if (e->button.button == SDL_BUTTON_LEFT) {
        SDL_DestroyTexture(env->grid[grid_x * env->col + grid_y]);

        game_play_move(env->g, grid_x, grid_y, 1);
        env->grid[grid_x * env->col + grid_y] = IMG_LoadTexture(
            ren, get_grill_texture(grid_x, grid_y,
                                   get_square(env->g, grid_x, grid_y)));

        printf("Left click on square (%d, %d)\n", grid_x, grid_y);
        printf("%s\n", get_grill_texture(grid_x, grid_y,
                                         get_square(env->g, grid_x, grid_y)));
      } else if (e->button.button == SDL_BUTTON_RIGHT) {
        SDL_DestroyTexture(env->grid[grid_x * env->col + grid_y]);
        game_play_move(env->g, grid_x, grid_y, -1);
        env->grid[grid_x * env->col + grid_y] = IMG_LoadTexture(
            ren, get_grill_texture(grid_x, grid_y,
                                   get_square(env->g, grid_x, grid_y)));
      }
    }
  } else {
    if (e->type == SDL_QUIT) {
      return true;
    }

    if (e->type == SDL_KEYDOWN) {
      bool change = true;
      switch (e->key.keysym.sym) {
      case SDLK_z:
        printf("Undo!\n");
        game_undo(env->g);
        return false;
      case SDLK_y:
        printf("Redo!\n");
        game_redo(env->g);
        return false;
      case SDLK_q:
        return true;

      case SDLK_r:
        printf("Everyday I'm shufflin'!\n");
        game_shuffle_orientation(env->g);
        reloadAll(ren, env);
        SDL_RenderClear(ren);
        render(win, ren, env);
        SDL_RenderPresent(ren);
        return false;

      case SDLK_s:
        if (game_solve(env->g)) {

          // free old grid textures and implement new ones
          reloadAll(ren, env);
          // render texture
          SDL_RenderClear(ren);
          render(win, ren, env);
          SDL_RenderPresent(ren);
        }
        return false;

      case SDLK_h:
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Help",
                                 env->help_text, win);
        printf(env->help_text);
        return false;

      case SDLK_p:
        game_print(env->g);
        return false;
      case SDLK_n:
        printf("Creating new random game\n");

        // Delete old game and textures
        if (env->g) {
          game_delete(env->g);
        }

        // Free old grid textures
        if (env->grid) {
          for (int i = 0; i < env->lign; i++) {
            for (int j = 0; j < env->col; j++) {
              if (env->grid[i * env->col + j]) {
                SDL_DestroyTexture(env->grid[i * env->col + j]);
                env->grid[i * env->col + j] = NULL;
              }
            }
          }
          free(env->grid);
          env->grid = NULL;
        }

        // Seed random number generator
        srand(time(NULL));

        // Random parameters (you can adjust these)
        uint nb_rows = 2 + rand() % 6;     // 2-8 rows
        uint nb_cols = 2 + rand() % 6;     // 2-8 columns
        bool wrapping = (rand() % 2 == 0); // 50% chance of wrapping
        uint nb_empty = (rand() % 4);      // 0-3 empty cells
        uint nb_extra = (rand() % 3);      // 0-2 extra pieces

        // Create new random game
        env->g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
        game_shuffle_orientation(env->g);

        // Update environment dimensions
        env->lign = game_nb_rows(env->g);
        env->col = game_nb_cols(env->g);

        // Allocate new grid
        env->grid = malloc(env->lign * env->col * sizeof(SDL_Texture *));
        if (!env->grid) {
          ERROR("malloc: %s\n", "env->grid");
        }
        // Make sure change remains true so textures get reloaded
        //for some reason cant use reloadAll here so just let it be
        for (int i = 0; i < env->lign; i++) {
          for (int j = 0; j < env->col; j++) {
            square s = get_square(env->g, i, j);
            env->grid[i * env->col + j] =
                IMG_LoadTexture(ren, get_grill_texture(i, j, s));
            if (!env->grid[i * env->col + j]) {
              ERROR("IMG_LoadTexture: %s\n", get_grill_texture(i, j, s));
            }
          }
        }
        SDL_RenderClear(ren);
        render(win, ren, env);
        SDL_RenderPresent(ren);
        return false;
      }
      if (change) {
        reloadAll(ren, env);
        SDL_RenderClear(ren);
        render(win, ren, env);
        SDL_RenderPresent(ren);
      }
    }
  }

  return false;
}

/* **************************************************************** */

// clean up env
void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {

  if (env->grid) {
    for (int i = 0; i < env->lign; i++) {
      for (int j = 0; j < env->col; j++) {
        if (env->grid[i * env->col + j]) {
          SDL_DestroyTexture(env->grid[i * env->col + j]);
        }
      }
    }
    free(env->grid);
  }

  if (env->background)
    SDL_DestroyTexture(env->background);
  if (env->text)
    SDL_DestroyTexture(env->text);
  if (env->title)
    SDL_DestroyTexture(env->title);
  if (env->help_title)
    SDL_DestroyTexture(env->help_title);
  if (env->won)
    SDL_DestroyTexture(env->won);

  if (env->g)
    game_delete(env->g);

  free(env);
}

/* **************************************************************** */
