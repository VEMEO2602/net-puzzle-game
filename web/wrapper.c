#include <emscripten/emscripten.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

EMSCRIPTEN_KEEPALIVE
game new_default(void) { return game_default(); }

EMSCRIPTEN_KEEPALIVE
void delete(game g) { game_delete(g); }

EMSCRIPTEN_KEEPALIVE
void play_move(game g, uint i, uint j, int nb_quarter_turns) {
    game_play_move(g, i, j, nb_quarter_turns);
}

EMSCRIPTEN_KEEPALIVE
bool is_game_won(game g) { return game_won(g); }

EMSCRIPTEN_KEEPALIVE
bool solve(game g) { return game_solve(g); }

EMSCRIPTEN_KEEPALIVE
uint get_nb_rows(game g) { return game_nb_rows(g); }

EMSCRIPTEN_KEEPALIVE
uint get_nb_cols(game g) { return game_nb_cols(g); }

EMSCRIPTEN_KEEPALIVE
shape get_piece_shape(game g, uint i, uint j) { return game_get_piece_shape(g, i, j); }

EMSCRIPTEN_KEEPALIVE
direction get_piece_orientation(game g, uint i, uint j) { return game_get_piece_orientation(g, i, j); }

EMSCRIPTEN_KEEPALIVE
void reset_orientation(game g) { game_reset_orientation(g); }

EMSCRIPTEN_KEEPALIVE
void shuffle_orientation(game g) { game_shuffle_orientation(g); }

EMSCRIPTEN_KEEPALIVE
game new_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty, uint nb_extra) {
    srand(time(NULL));
    return game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
}

EMSCRIPTEN_KEEPALIVE
void undo(game g) { game_undo(g); }

EMSCRIPTEN_KEEPALIVE
void redo(game g) { game_redo(g); }
