#include <stdio.h>
#include "game.h"
#include "ui.h"

int main(void) {
    Game g;
    game_init(&g);

    while (!game_is_over(&g)) {
        int r1, c1, r2, c2;

        print_board(&g);
        if (!read_move(&g, &r1, &c1, &r2, &c2)) {
            printf("\nInput ended. Game aborted.\n");
            return 1;
        }
        if (!game_is_valid_move(&g, r1, c1, r2, c2)) {
            printf("Invalid move: dots must be adjacent, on the board, "
                   "and the line must not already exist.\n");
            continue;
        }
        game_apply_move(&g, r1, c1, r2, c2);
        print_scores(&g);
    }

    print_board(&g);
    print_scores(&g);
    print_winner(&g);
    return 0;
}
