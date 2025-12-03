#ifndef MOVE_H
#define MOVE_H

#include"game.h"
#include"board.h"

int execute_move(GameState* game,int row,int col);
void update_game_state(GameState* game);
int possible_connections_for_peg(GameState* game,Position pos,Position* connections);

void add_automatic_connections(GameState* game, int row, int col);
int is_valid_connection(GameState* game, Position from, Position to, Player player);
int add_connection(GameState* game, Position from, Position to, Player player);
int is_knight_move(int from_row,int from_col,int to_row,int to_col);

#endif
