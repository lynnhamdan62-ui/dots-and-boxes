#ifndef GAME_H
#define GAME_H

#define BOX_ROWS 4
#define BOX_COLS 5
#define DOT_ROWS (BOX_ROWS + 1)
#define DOT_COLS (BOX_COLS + 1)

typedef struct {
    int horiz[DOT_ROWS][BOX_COLS];
    int vert[BOX_ROWS][DOT_COLS];
    char owner[BOX_ROWS][BOX_COLS];
    int score[2];
    int boxes_claimed;
    int current;
} Game;

void game_init(Game *g);
char game_player_char(int player);
int  game_is_valid_move(Game *g, int r1, int c1, int r2, int c2);
int  game_apply_move(Game *g, int r1, int c1, int r2, int c2);
int  game_is_over(const Game *g);

#endif
