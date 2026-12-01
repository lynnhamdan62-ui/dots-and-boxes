#include "bot.h"

/* Step 1 placeholder: plays the first line that is not drawn yet.
   It is always valid. The real strategy replaces this in the next step. */
int bot_choose_move(const Game *g, int *r1, int *c1, int *r2, int *c2) {
    int r, c;

    for (r = 0; r < DOT_ROWS; r++)
        for (c = 0; c < BOX_COLS; c++)
            if (!g->horiz[r][c]) {
                *r1 = r; *c1 = c; *r2 = r; *c2 = c + 1;
                return 1;
            }

    for (r = 0; r < BOX_ROWS; r++)
        for (c = 0; c < DOT_COLS; c++)
            if (!g->vert[r][c]) {
                *r1 = r; *c1 = c; *r2 = r + 1; *c2 = c;
                return 1;
            }

    return 0;
}
