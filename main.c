#include <stdio.h>
#include "game.h"
#include "ui.h"
#include "bot.h"

/* Returns 1 (two players), 2 (against the bot), or 0 if input ended. */
static int choose_mode(void) {
    char line[64];
    int mode;

    for (;;) {
        printf("Dots and Boxes\n");
        printf("1. Two players\n");
        printf("2. Play against the bot (you are Player A)\n");
        printf("Choose a mode (1 or 2): ");
        if (fgets(line, sizeof line, stdin) == NULL) return 0;
        if (sscanf(line, "%d", &mode) == 1 && (mode == 1 || mode == 2))
            return mode;
        printf("Please enter 1 or 2.\n\n");
    }
}

int main(void) {
    Game g;
    int mode = choose_mode();

    if (mode == 0) {
        printf("\nInput ended. Game aborted.\n");
        return 1;
    }
    game_init(&g);

    while (!game_is_over(&g)) {
        int r1, c1, r2, c2;
        int bot_turn = (mode == 2 && g.current == 1);

        print_board(&g);

        if (bot_turn) {
            if (!bot_choose_move(&g, &r1, &c1, &r2, &c2)) {
                printf("Bot has no move left.\n");
                return 1;
            }
            if (!game_is_valid_move(&g, r1, c1, r2, c2)) {
                printf("Internal error: the bot chose an invalid move.\n");
                return 1;
            }
            printf("Bot (Player B) plays: %d %d %d %d\n", r1, c1, r2, c2);
        } else {
            if (!read_move(&g, &r1, &c1, &r2, &c2)) {
                printf("\nInput ended. Game aborted.\n");
                return 1;
            }
            if (!game_is_valid_move(&g, r1, c1, r2, c2)) {
                printf("Invalid move: dots must be adjacent, on the board, "
                       "and the line must not already exist.\n");
                continue;
            }
        }

        game_apply_move(&g, r1, c1, r2, c2);
        print_scores(&g);
    }

    print_board(&g);
    print_scores(&g);
    print_winner(&g);
    return 0;
}
