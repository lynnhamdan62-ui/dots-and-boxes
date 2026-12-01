#ifndef BOT_H
#define BOT_H

#include "game.h"

/* Chooses a move for the player whose turn it is (g->current).
   Returns 1 and fills the four coordinates, or 0 if no move is left. */
int bot_choose_move(const Game *g, int *r1, int *c1, int *r2, int *c2);

#endif
