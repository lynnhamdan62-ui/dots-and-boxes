#ifndef UI_H
#define UI_H

#include "game.h"

void print_board(const Game *g);
void print_scores(const Game *g);
void print_winner(const Game *g);
int  read_move(const Game *g, int *r1, int *c1, int *r2, int *c2);

#endif
