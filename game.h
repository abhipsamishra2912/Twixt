#ifndef GAME_H
#define GAME_H

#include "constants.h"

typedef enum Player{
    RED,
    BLACK,
    NONE
}Player;

typedef enum CellState{
    EMPTY,
    RED_PEG,
    BLACK_PEG
}CellState;

typedef enum GameStatus{
    ONGOING,
    RED_WON,
    BLACK_WON
}GameStatus;

typedef struct Position{
    int row;
    int col;
}Position;

typedef struct Connection{
    Position from;
    Position to;
    Player player;
}Connection;

typedef struct GameState{
    CellState board[BOARD_SIZE][BOARD_SIZE];
    Player current_player;
    GameStatus status;
    int move_count;

    Connection connections[500];
    int num_connections;
}GameState;

void init_game(GameState* game);
void switch_player(GameState* game);
Player get_current_player(GameState* game);
int is_game_over(GameState* game);
int check_red_win(GameState* game);
int check_black_win(GameState* game);

#endif
