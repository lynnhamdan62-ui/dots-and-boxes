#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bot.h"

/* When this many lines (or fewer) are still undrawn, the bot solves the rest
   of the game exactly instead of using rules of thumb. */
#define SOLVE_LIMIT 18
#define MAX_EDGES   (DOT_ROWS * BOX_COLS + BOX_ROWS * DOT_COLS)   /* 49 */
#define UNKNOWN     127

typedef struct {
    int r1, c1, r2, c2;
} Edge;

/* ---------- helpers ---------- */

static int box_sides(const Game *g, int br, int bc) {
    return g->horiz[br][bc] + g->horiz[br + 1][bc] +
           g->vert[br][bc]  + g->vert[br][bc + 1];
}

/* Collects every line that is not drawn yet. Returns how many. */
static int list_edges(const Game *g, Edge *out) {
    int n = 0, r, c;

    for (r = 0; r < DOT_ROWS; r++)
        for (c = 0; c < BOX_COLS; c++)
            if (!g->horiz[r][c]) {
                out[n].r1 = r; out[n].c1 = c;
                out[n].r2 = r; out[n].c2 = c + 1;
                n++;
            }
    for (r = 0; r < BOX_ROWS; r++)
        for (c = 0; c < DOT_COLS; c++)
            if (!g->vert[r][c]) {
                out[n].r1 = r;     out[n].c1 = c;
                out[n].r2 = r + 1; out[n].c2 = c;
                n++;
            }
    return n;
}

/* Looks at the (one or two) boxes touching line e, before it is drawn:
   *max_sides = most sides any of them has now, *sum_sides = total sides.
   max 3 -> drawing e completes a box.  max 2 -> drawing e hands a box away.
   max 0 or 1 -> drawing e is safe. */
static void touching(const Game *g, const Edge *e, int *max_sides, int *sum_sides) {
    int br[2], bc[2], i;

    *max_sides = 0;
    *sum_sides = 0;
    if (e->r1 == e->r2) {                       /* horizontal line */
        br[0] = e->r1 - 1; bc[0] = e->c1;
        br[1] = e->r1;     bc[1] = e->c1;
    } else {                                    /* vertical line */
        br[0] = e->r1; bc[0] = e->c1 - 1;
        br[1] = e->r1; bc[1] = e->c1;
    }
    for (i = 0; i < 2; i++) {
        int s;
        if (br[i] < 0 || br[i] >= BOX_ROWS || bc[i] < 0 || bc[i] >= BOX_COLS)
            continue;
        s = box_sides(g, br[i], bc[i]);
        if (s > *max_sides) *max_sides = s;
        *sum_sides += s;
    }
}

static void give(const Edge *e, int *r1, int *c1, int *r2, int *c2) {
    *r1 = e->r1; *c1 = e->c1; *r2 = e->r2; *c2 = e->c2;
}

/* How many boxes could be grabbed in a row, greedily, from this position?
   g is a copy (passed by value), so the real game is untouched. */
static int capture_run(Game g) {
    Edge e[MAX_EDGES];
    int total = 0, found = 1;

    while (found) {
        int n = list_edges(&g, e), i;
        found = 0;
        for (i = 0; i < n; i++) {
            int mx, sm;
            touching(&g, &e[i], &mx, &sm);
            if (mx == 3) {
                total += game_apply_move(&g, e[i].r1, e[i].c1, e[i].r2, e[i].c2);
                found = 1;
                break;
            }
        }
    }
    return total;
}

/* ---------- exact endgame solver ---------- */

typedef struct {
    Edge edge[SOLVE_LIMIT];
    int n;
    signed char *memo;    /* memo[mask] = best (my boxes - opponent boxes) */
} Solver;

/* mask: bit i set = edge[i] already drawn.  Returns the best future
   difference (boxes for the player to move minus boxes for the opponent). */
static int solve(Solver *s, const Game *g, unsigned mask) {
    unsigned full = (1u << s->n) - 1u;
    int i, best = -100;

    if (mask == full) return 0;
    if (s->memo[mask] != UNKNOWN) return s->memo[mask];

    for (i = 0; i < s->n; i++) {
        Game next;
        int done, val;

        if (mask & (1u << i)) continue;
        next = *g;
        done = game_apply_move(&next, s->edge[i].r1, s->edge[i].c1,
                                      s->edge[i].r2, s->edge[i].c2);
        if (done > 0)       /* same player moves again */
            val = done + solve(s, &next, mask | (1u << i));
        else
            val = -solve(s, &next, mask | (1u << i));
        if (val > best) best = val;
    }
    s->memo[mask] = (signed char)best;
    return best;
}

static int endgame_move(const Game *g, const Edge *e, int n,
                        int *r1, int *c1, int *r2, int *c2) {
    Solver s;
    int i, best = -100, best_i = 0;

    s.n = n;
    for (i = 0; i < n; i++) s.edge[i] = e[i];
    s.memo = malloc((size_t)1 << n);
    if (s.memo == NULL) return 0;
    memset(s.memo, UNKNOWN, (size_t)1 << n);

    for (i = 0; i < n; i++) {
        Game next = *g;
        int done = game_apply_move(&next, e[i].r1, e[i].c1, e[i].r2, e[i].c2);
        int val = (done > 0) ? done + solve(&s, &next, 1u << i)
                             : -solve(&s, &next, 1u << i);
        if (val > best) { best = val; best_i = i; }
    }
    free(s.memo);
    give(&e[best_i], r1, c1, r2, c2);
    return 1;
}

/* ---------- main entry point ---------- */

int bot_choose_move(const Game *g, int *r1, int *c1, int *r2, int *c2) {
    static int seeded = 0;
    Edge e[MAX_EDGES];
    int n, i, mx, sm, pick = -1, ties = 0, best;

    if (!seeded) { srand((unsigned)time(NULL)); seeded = 1; }

    n = list_edges(g, e);
    if (n == 0) return 0;

    /* Few lines left: solve the rest of the game exactly. */
    if (n <= SOLVE_LIMIT)
        return endgame_move(g, e, n, r1, c1, r2, c2);

    /* Rule 1: complete a box whenever possible. */
    for (i = 0; i < n; i++) {
        touching(g, &e[i], &mx, &sm);
        if (mx == 3) { give(&e[i], r1, c1, r2, c2); return 1; }
    }

    /* Rule 2: otherwise draw a safe line (no box ends up with 3 sides).
       Prefer lines touching boxes with the fewest sides; ties are random. */
    best = 100;
    for (i = 0; i < n; i++) {
        touching(g, &e[i], &mx, &sm);
        if (mx > 1) continue;
        if (sm < best) { best = sm; pick = i; ties = 1; }
        else if (sm == best && rand() % ++ties == 0) pick = i;
    }
    if (pick >= 0) { give(&e[pick], r1, c1, r2, c2); return 1; }

    /* Rule 3: no safe line left. Hand over as few boxes as possible. */
    best = 1000;
    for (i = 0; i < n; i++) {
        Game next = *g;
        int given;
        game_apply_move(&next, e[i].r1, e[i].c1, e[i].r2, e[i].c2);
        given = capture_run(next);
        if (given < best) { best = given; pick = i; ties = 1; }
        else if (given == best && rand() % ++ties == 0) pick = i;
    }
    give(&e[pick], r1, c1, r2, c2);
    return 1;
}
