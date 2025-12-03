#ifndef BOARD_H
#define BOARD_H

#include"game.h"

void display_board(GameState* game);
void initialize_board(GameState* game);
int place_peg(GameState* game,int row,int col,Player player);
int is_position_valid(int row,int col);
int is_cell_empty(GameState* game,int row,int col);
int is_move_valid(GameState* game,int row,int col,Player player);
int connections_cross(Position p1, Position p2, Position p3, Position p4);
int is_border_placement_valid(int row,int col,Player player);

#endif
