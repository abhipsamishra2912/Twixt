#include <stdio.h>
#include <stdlib.h>

#include"move.h"
#include"constants.h"
#include"board.h"
#include"game.h"
#include"input.h"

int execute_move(GameState* game,int row,int col){
    Player current_player=get_current_player(game);

    if(is_position_valid(row,col)==0){
        printf("Position out of bounds!\n");
        return ERROR;
    }
    
    if(!is_border_placement_valid(row,col,current_player)){
        printf("Cannot place peg at this position!\n");
        return ERROR;
    }

    if(is_cell_empty(game,row,col)==0){
        printf("Cell already full!\n");
        return ERROR;
    }
    
    int result=place_peg(game,row,col,current_player);

    if(result!=SUCCESS){
       if(result==INVALID_MOVE){
            printf("Error:Peg placement violates border rules!\n");
        }
        else if(result==CELL_OCCUPIED){
            printf("Error:Cell already occupied!\n");
        }
        else{
            printf("Error placing peg (Code %d)!\n",result); 
        }
        return result; 
    }
    add_automatic_connections(game,row,col);
    
    if(check_red_win(game)) {
        printf("RED WINS!\n");
        game->status=RED_WON;
    }
    else if(check_black_win(game)) {
        printf("BLACK WINS!\n");
        game->status=BLACK_WON;
    }

    game->move_count++;
    return SUCCESS;
}

void update_game_state(GameState* game){

    if(check_red_win(game)){
        printf("RED WINS!\n");
        game->status=RED_WON;
        return;
    }

    if (check_black_win(game)) {
        printf("BLACK WINS!\n");
       game->status=BLACK_WON;
        return;
    }
}

int is_knight_move(int from_row,int from_col,int to_row,int to_col) {

    int row_diff=abs(to_row-from_row);
    int col_diff=abs(to_col-from_col);
    
    if((row_diff==2 && col_diff==1) || (row_diff==1 && col_diff==2)){
        return 1; 
    }
    
    return 0; 
}

void add_automatic_connections(GameState* game,int row,int col){
    Player current=game->current_player;
    
    int knight_moves[8][2]={
        {-2,-1},{-2, 1},
        {-1,-2},{-1, 2},
        {1,-2},{1, 2},
        {2,-1},{2, 1}
    };
    
    for(int i=0;i<8;i++){
        int new_row=row+knight_moves[i][0];
        int new_col=col+knight_moves[i][1];
        
        if(is_position_valid(new_row,new_col)&& game->board[new_row][new_col]==(current==RED?RED_PEG:BLACK_PEG)){
            
            Position from={row,col};
            Position to={new_row,new_col};
            
            add_connection(game,from,to,current);
        }
    }
}

int add_connection(GameState* game,Position from,Position to,Player player){
    if(!is_valid_connection(game,from,to,player)){
        return ERROR;
    }
    
    for(int i=0;i<game->num_connections;i++){
        if((game->connections[i].from.row==from.row && game->connections[i].from.col==from.col &&
            game->connections[i].to.row==to.row && game->connections[i].to.col==to.col) ||
            (game->connections[i].from.row==to.row && game->connections[i].from.col==to.col &&
            game->connections[i].to.row==from.row && game->connections[i].to.col==from.col)) {
            return SUCCESS;  
        }
    }
    
    game->connections[game->num_connections].from=from;
    game->connections[game->num_connections].to=to;
    game->connections[game->num_connections].player=player;
    game->num_connections++;
    
    return SUCCESS;
}

int is_valid_connection(GameState* game,Position from,Position to,Player player){
    if(!is_knight_move(from.row,from.col,to.row,to.col)) return 0;

    for(int i=0;i<game->num_connections;i++){
        if(connections_cross(from,to,game->connections[i].from,game->connections[i].to)){
            return 0; 
        }
    }
    return 1;
}

int possible_connections_for_peg(GameState* game,Position pos,Position* connections){
    return 0;
}
