#include<stdio.h>
#include <string.h>

#include"game.h"
#include"board.h"
#include"constants.h"

int check_path_dfs(GameState* game, int r, int c, int visited[BOARD_SIZE][BOARD_SIZE], Player player);

void init_game(GameState* game){
    initialize_board(game);
    game->current_player=RED;
    game->status=ONGOING;
    game->move_count=0;

    game->num_connections=0;
}

void switch_player(GameState* game){
    if(game->current_player==RED){
        game->current_player=BLACK;
    }
    else if(game->current_player==BLACK){
        game->current_player=RED;
    }
}

Player get_current_player(GameState* game){
    return game->current_player;
}

int is_game_over(GameState* game){
    if(check_red_win(game)){
        game->status=RED_WON;
        return 1;
    }
    
    if(check_black_win(game)){
        game->status=BLACK_WON;
        return 1;
    }
    
    return 0;
}

int check_path_dfs(GameState* game, int r, int c, int visited[BOARD_SIZE][BOARD_SIZE], Player player) {
    visited[r][c] = 1;

    if (player == RED && r == LAST_ROW - 1) return 1;
    if (player == BLACK && c == LAST_COL - 1) return 1;

    for(int i = 0; i < game->num_connections; i++) {
        Connection conn = game->connections[i];
        
        if(conn.player != player) continue;

        int nr = -1, nc = -1;

        if(conn.from.row == r && conn.from.col == c) {
            nr = conn.to.row;
            nc = conn.to.col;
        } 
        else if(conn.to.row == r && conn.to.col == c) {
            nr = conn.from.row;
            nc = conn.from.col;
        }

        if(nr != -1 && !visited[nr][nc]) {
            if(check_path_dfs(game, nr, nc, visited, player)) {
                return 1;
            }
        }
    }

    return 0;
}

int check_red_win(GameState* game){
    int visited[BOARD_SIZE][BOARD_SIZE];
    memset(visited, 0, sizeof(visited));
    
    int start_row = FIRST_ROW + 1;
    
    for(int col = FIRST_COL + 1; col <= LAST_COL - 1; col++){
        if(game->board[start_row][col] == RED_PEG && !visited[start_row][col]){
            if(check_path_dfs(game, start_row, col, visited, RED)) {
                return 1;
            }
        }
    }
    
    return 0;
}

int check_black_win(GameState* game){
    int visited[BOARD_SIZE][BOARD_SIZE];
    memset(visited, 0, sizeof(visited));

    int start_col = FIRST_COL + 1;

    for(int row = FIRST_ROW + 1; row <= LAST_ROW - 1; row++){
        if(game->board[row][start_col] == BLACK_PEG && !visited[row][start_col]){
            if(check_path_dfs(game, row, start_col, visited, BLACK)) {
                return 1;
            }
        }
    }

    return 0;
}
