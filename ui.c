#include <stdio.h>
#include "ui.h"

void print_board(const Game *g) {
    int r, c;

    printf("\n  ");
    for (c = 0; c < DOT_COLS; c++) printf("%d ", c);
    printf("\n");

    for (r = 0; r < DOT_ROWS; r++) {
        printf("%d ", r);
        for (c = 0; c < DOT_COLS; c++) {
            printf(".");
            if (c < BOX_COLS) printf("%c", g->horiz[r][c] ? '-' : ' ');
        }
        printf("\n");

        if (r < BOX_ROWS) {
            printf("  ");
            for (c = 0; c < DOT_COLS; c++) {
                printf("%c", g->vert[r][c] ? '|' : ' ');
                if (c < BOX_COLS) printf("%c", g->owner[r][c]);
            }
            printf("\n");
        }
    }
}

void print_scores(const Game *g) {
    printf("*****************************************************\n");
    printf("Player A score: %d\n", g->score[0]);
    printf("Player B score: %d\n", g->score[1]);
    printf("*****************************************************\n");
}

void print_winner(const Game *g) {
    if (g->score[0] > g->score[1])
        printf("Player A wins with %d boxes to %d!\n", g->score[0], g->score[1]);
    else if (g->score[1] > g->score[0])
        printf("Player B wins with %d boxes to %d!\n", g->score[1], g->score[0]);
    else
        printf("It's a tie, %d boxes each!\n", g->score[0]);
}

int read_move(const Game *g, int *r1, int *c1, int *r2, int *c2) {
    char line[128];

    for (;;) {
        printf("Player %c's turn. Enter the row and column of the first dot "
               "(e.g., A0 -> 0 0) and second dot:\n",
               game_player_char(g->current));
        if (fgets(line, sizeof line, stdin) == NULL) return 0;
        if (sscanf(line, "%d %d %d %d", r1, c1, r2, c2) == 4) return 1;
        printf("Please enter four numbers: row1 col1 row2 col2.\n");
    }
}
