#include <stdlib.h>
#include <string.h>
#include "game.h"

void game_init(Game *g) {
    int r, c;
    memset(g, 0, sizeof *g);
    for (r = 0; r < BOX_ROWS; r++)
        for (c = 0; c < BOX_COLS; c++)
            g->owner[r][c] = ' ';
}

char game_player_char(int player) {
    return player == 0 ? 'A' : 'B';
}

static int *edge_at(Game *g, int r1, int c1, int r2, int c2) {
    if (r1 < 0 || r1 >= DOT_ROWS || r2 < 0 || r2 >= DOT_ROWS ||
        c1 < 0 || c1 >= DOT_COLS || c2 < 0 || c2 >= DOT_COLS)
        return NULL;
    if (r1 == r2 && abs(c1 - c2) == 1)
        return &g->horiz[r1][c1 < c2 ? c1 : c2];
    if (c1 == c2 && abs(r1 - r2) == 1)
        return &g->vert[r1 < r2 ? r1 : r2][c1];
    return NULL;
}

int game_is_valid_move(Game *g, int r1, int c1, int r2, int c2) {
    int *e = edge_at(g, r1, c1, r2, c2);
    return e != NULL && *e == 0;
}

static int claim_if_complete(Game *g, int br, int bc) {
    if (br < 0 || br >= BOX_ROWS || bc < 0 || bc >= BOX_COLS) return 0;
    if (g->owner[br][bc] != ' ') return 0;
    if (g->horiz[br][bc] && g->horiz[br + 1][bc] &&
        g->vert[br][bc] && g->vert[br][bc + 1]) {
        g->owner[br][bc] = game_player_char(g->current);
        g->score[g->current]++;
        g->boxes_claimed++;
        return 1;
    }
    return 0;
}

int game_apply_move(Game *g, int r1, int c1, int r2, int c2) {
    int *e = edge_at(g, r1, c1, r2, c2);
    int done = 0;

    if (e == NULL || *e != 0) return -1;
    *e = 1;

    if (r1 == r2) {
        int c = c1 < c2 ? c1 : c2;
        done += claim_if_complete(g, r1 - 1, c);
        done += claim_if_complete(g, r1, c);
    } else {
        int r = r1 < r2 ? r1 : r2;
        done += claim_if_complete(g, r, c1 - 1);
        done += claim_if_complete(g, r, c1);
    }

    if (done == 0) g->current = 1 - g->current;
    return done;
}

int game_is_over(const Game *g) {
    return g->boxes_claimed == BOX_ROWS * BOX_COLS;
}
